#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

#include "platform/single_instance.h"
#include "../../apps/neo_editor/platform/single_instance.cpp"

namespace {
int failures = 0;
void check(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void put(const std::filesystem::path& path, const std::string& content) {
    std::ofstream stream(path, std::ios::binary | std::ios::trunc);
    stream << content;
    check(bool(stream), "write forward request fixture");
}

std::wstring environmentValue(const wchar_t* name) {
    const DWORD size = GetEnvironmentVariableW(name, nullptr, 0);
    if (size == 0) return {};
    std::wstring value(size, L'\0');
    const DWORD written = GetEnvironmentVariableW(name, value.data(), size);
    value.resize(written);
    return value;
}

void setEnvironmentValue(const wchar_t* name, const std::wstring& value) {
    SetEnvironmentVariableW(name, value.empty() ? nullptr : value.c_str());
}
} // namespace

int main() {
    const std::filesystem::path directory = std::filesystem::absolute(
        std::filesystem::temp_directory_path() /
        (L"eui-edits-single-instance-test-" + std::to_wstring(GetCurrentProcessId())));
    std::error_code error;
    std::filesystem::remove_all(directory, error);
    std::filesystem::create_directories(directory, error);
    if (error) return 2;

    const std::wstring oldTmp = environmentValue(L"TMP");
    const std::wstring oldTemp = environmentValue(L"TEMP");
    setEnvironmentValue(L"TMP", directory.wstring());
    setEnvironmentValue(L"TEMP", directory.wstring());

    const std::filesystem::path legacy = directory / L"EUI-Edits.next-open";

    // Old single-path protocol remains readable, including activation-only empty files.
    put(legacy, "C:/legacy.txt");
    auto paths = neo::platform::takeSingleInstanceOpenPaths();
    check(paths.size() == 1 && paths.front() == "C:/legacy.txt", "legacy single path is consumed");
    check(!std::filesystem::exists(legacy, error), "legacy request is removed after consumption");
    put(legacy, "");
    check(neo::platform::takeSingleInstanceOpenPaths().empty(), "empty legacy request only wakes the existing instance");
    check(!std::filesystem::exists(legacy, error), "empty legacy request is removed");

    // Multiple forwarded files use independent queue files; order is deterministic
    // and temporary/invalid files are ignored.
    put(directory / L"EUI-Edits.next-open.4242.000002.req", "C:/second.txt");
    put(directory / L"EUI-Edits.next-open.4242.000001.req", "C:/first.txt");
    put(directory / L"EUI-Edits.next-open.4242.000003.req", "");
    put(directory / L"EUI-Edits.next-open.4242.000004.req.tmp", "C:/ignored.txt");
    paths = neo::platform::takeSingleInstanceOpenPaths();
    check(paths.size() == 2 && paths[0] == "C:/first.txt" && paths[1] == "C:/second.txt",
          "queued requests are consumed together in filename order");
    const wchar_t* consumed[] = {
        L"EUI-Edits.next-open.4242.000001.req",
        L"EUI-Edits.next-open.4242.000002.req",
        L"EUI-Edits.next-open.4242.000003.req",
    };
    for (const auto* name : consumed) {
        check(!std::filesystem::exists(directory / name, error), "consumed queue request is removed");
    }
    check(std::filesystem::exists(directory / L"EUI-Edits.next-open.4242.000004.req.tmp", error),
          "unfinished temporary request is left alone");
    check(neo::platform::takeSingleInstanceOpenPaths().empty(), "second consumption is empty");

    setEnvironmentValue(L"TMP", oldTmp);
    setEnvironmentValue(L"TEMP", oldTemp);
    std::filesystem::remove_all(directory, error);
    if (failures != 0) {
        std::cerr << failures << " single-instance checks failed\n";
        return 1;
    }
    return 0;
}
#else
int main() { return 0; }
#endif
