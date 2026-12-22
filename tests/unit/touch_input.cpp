#include "components/input.h"
#include "core/app/dsl_window_runtime.h"
#include "core/input/input_state.h"
#include "core/input/touch_gesture.h"

#include <cmath>
#include <iostream>
#include <string>

namespace {
using Model = components::input_detail::InputModel;
using State = Model::InputState;

int failures = 0;
void check(bool value, const char* message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

bool near(double a, double b, double epsilon = 0.01) {
    return std::fabs(a - b) <= epsilon;
}

void verifyGestureMath() {
    check(near(core::touch::slopPixels(1.0f), 8.0), "touch slop at 100% DPI");
    check(near(core::touch::slopPixels(1.5f), 12.0), "touch slop scales with DPI");
    check(core::touch::decideMove(false, 3.0, 4.0, 8.0) == core::touch::Gesture::Pending,
          "movement inside slop stays pending");
    check(core::touch::decideMove(false, 9.0, 0.0, 8.0) == core::touch::Gesture::Pan,
          "single-finger movement becomes a pan");
    check(core::touch::decideMove(true, 0.0, 9.0, 8.0) == core::touch::Gesture::Select,
          "double-tap drag extends the word selection");

    core::touch::VelocityTracker tracker;
    tracker.reset();
    tracker.add(0.0, 0.0, 0.0);
    tracker.add(0.05, 10.0, 0.0);
    tracker.add(0.10, 20.0, 0.0);
    double vx = 0.0, vy = 0.0;
    tracker.velocity(0.10, vx, vy);
    check(near(vx, 200.0, 0.01) && near(vy, 0.0, 0.01), "velocity uses the recent sample window");
    tracker.velocity(0.50, vx, vy);
    check(near(vx, 0.0, 0.01) && near(vy, 0.0, 0.01), "paused finger reports zero fling velocity");

    core::touch::FlingStep step = core::touch::advanceFling(1000.0, 0.0, 1.0 / 60.0);
    check(step.dx > 0.0 && step.vx > 0.0 && step.vx < 1000.0 && step.active,
          "fling decays velocity and advances displacement");
    core::touch::FlingStep stopped = core::touch::advanceFling(10.0, 0.0, 1.0 / 60.0);
    check(!stopped.active && near(stopped.dx, 0.0) && near(stopped.dy, 0.0),
          "fling stops below the velocity threshold");
}

void verifyQueueContract() {
    int windowTag = 0;
    const auto window = reinterpret_cast<core::window::Handle>(&windowTag);

    core::queueTouchPointerButton(window, 15.0, 25.0, core::PointerButton::Left,
                                  core::PointerAction::Press, {}, 2);
    core::queueTouchPointerButton(window, 15.0, 25.0, core::PointerButton::Left,
                                  core::PointerAction::Release, {}, 2);
    core::queueTouchScrollInput(window, 40.0, 60.0, 5.0, -12.0);
    const auto events = core::consumePointerEvents(window);
    const auto scroll = core::consumeScrollInput(window);
    check(events.size() == 2 && events[0].touch && events[0].clickCount == 2 &&
              events[1].touch && events[1].clickCount == 2 &&
              events[1].isRelease(core::PointerButton::Left),
          "touch press/release pair keeps touch flag and click count");
    check(scroll.touch && scroll.hasPosition && near(scroll.sourceX, 40.0) &&
              near(scroll.sourceY, 60.0) && near(scroll.pixelX, 5.0) &&
              near(scroll.pixelY, -12.0) && scroll.active(),
          "touch scroll keeps pixel deltas and contact position");
    const auto cleared = core::consumeScrollInput(window);
    check(!cleared.active() && !cleared.hasPosition && !cleared.touch,
          "touch scroll queue resets after consumption");

    core::queuePointerMotion(window, 7.0, 8.0, {}, {});
    const auto mouse = core::consumePointerEvents(window);
    check(mouse.size() == 1 && !mouse[0].touch && mouse[0].clickCount == 1,
          "mouse pointer events stay non-touch");
    core::releaseInputQueue(window);
}

void verifyWordRange() {
    const std::string text = "alpha beta, \xe5\x86\x99\xe4\xbb\xa3\xe7\xa0\x81 hello,"
                             "\xe4\xb8\x96\xe7\x95\x8c\xf0\x9f\x99\x82! end";
    auto range = Model::wordRangeAt(text, static_cast<int>(text.find("alpha")) + 1);
    check(range.first == 0 && range.second == 5, "ASCII word range");
    const int hello = static_cast<int>(text.find("hello"));
    range = Model::wordRangeAt(text, hello + 2);
    check(range.first == hello && range.second == hello + 5, "word after UTF-8 text");
    const int world = static_cast<int>(text.find("\xe4\xb8\x96")) + 3;
    const auto worldRange = Model::wordRangeAt(text, world);
    const int worldBegin = static_cast<int>(text.find("\xe4\xb8\x96"));
    check(worldRange.first == worldBegin && worldRange.second == worldBegin + 6,
          "contiguous CJK characters form one word");
    const int emoji = static_cast<int>(text.find("\xf0\x9f\x99\x82"));
    range = Model::wordRangeAt(text, emoji);
    check(range.first == emoji && range.second == emoji + 4, "emoji boundary stays intact");
    // Every returned boundary remains a valid UTF-8 start.
    check(Model::clampUtf8Boundary(text, range.first) == range.first &&
              Model::clampUtf8Boundary(text, range.second) == range.second,
          "word boundaries land on UTF-8 codepoint edges");
}

void verifyEditorTouchBehavior() {
    int windowTag = 0;
    const auto window = reinterpret_cast<core::window::Handle>(&windowTag);
    core::dsl::Runtime runtime;
    runtime.initialize();
    State* state = nullptr;
    std::string text = "alpha beta gamma\n";
    for (int i = 0; i < 80; ++i) {
        text += "second line with words\n";
    }
    app::DslWindowRequest request;
    request.pageId = "touch-input";
    request.compose = [&](core::dsl::Ui& ui, const core::dsl::Screen&) {
        state = &ui.state<State>("editor");
        components::input(ui, "editor").position(20, 20).size(500, 140)
            .inset(8).fontFamily("monospace").fontSize(16)
            .value(text).multiline(true).wordWrap(true).caretBlink(false)
            .transition(core::Transition::none()).build();
    };
    app::ResizeComposeThrottle throttle;
    bool composed = false, paintRequested = false;
    float width = 0, height = 0;
    app::detail::WindowUpdateArgs args;
    args.window = window;
    args.logicalWidth = 640;
    args.logicalHeight = 300;
    args.deltaSeconds = 1.0f / 120.0f;
    auto frame = [&] {
        paintRequested = false;
        return app::detail::updateWindowFrame(runtime, request, throttle, composed,
                                             width, height, paintRequested, args);
    };
    frame();
    check(state != nullptr, "editor fixture composed");
    if (state != nullptr) {
        // First assignment places the caret at the end; reset to the top so
        // pointer coordinates hit the first line.
        state->cursor = 0;
        state->selectionStart = 0;
        state->selectionEnd = 0;
        state->dragAnchor = 0;
        state->verticalScroll = 0.0f;
        state->horizontalScroll = 0.0f;
        state->followCaret = false;
        runtime.compose(request.pageId, args.logicalWidth, args.logicalHeight,
                        [&](core::dsl::Ui& ui, const core::dsl::Screen& screen) {
            request.compose(ui, screen);
        });
    }
    frame();
    check(state != nullptr && state->verticalScroll == 0.0f, "editor fixture top is visible");

    // A tap (queued press+release) places the caret without depending on hover.
    core::queueTouchPointerButton(window, 45, 38, core::PointerButton::Left,
                                  core::PointerAction::Press, {}, 1);
    core::queueTouchPointerButton(window, 45, 38, core::PointerButton::Left,
                                  core::PointerAction::Release, {}, 1);
    frame();
    check(state->cursor > 0 && !Model::hasTextSelection(*state),
          "touch tap places the caret and collapses selection");

    // Double-tap selects the word under the contact.
    core::queueTouchPointerButton(window, 45, 38, core::PointerButton::Left,
                                  core::PointerAction::Press, {}, 2);
    core::queueTouchPointerButton(window, 45, 38, core::PointerButton::Left,
                                  core::PointerAction::Release, {}, 2);
    frame();
    const auto wordSelection = Model::selectionRange(*state);
    check(wordSelection.first == 0 && wordSelection.second == 5,
          "touch double-tap selects the word at the pointer");

    // Double-tap drag extends past the selected word.
    core::queueTouchPointerButton(window, 45, 38, core::PointerButton::Left,
                                  core::PointerAction::Press, {}, 2);
    core::queueTouchPointerMotion(window, 190, 38, core::PointerButton::Left, {});
    frame();
    const auto extended = Model::selectionRange(*state);
    check(extended.first == 0 && extended.second > 5,
          "double-tap drag extends selection beyond the word");
    core::queueTouchPointerButton(window, 190, 38, core::PointerButton::Left,
                                  core::PointerAction::Release, {}, 2);
    frame();
    check(!state->selecting, "touch release ends selection drag");

    // Tap to clear selection, then pan: content follows the finger (finger up
    // increases verticalScroll) and selection/caret do not change.
    core::queueTouchPointerButton(window, 300, 38, core::PointerButton::Left,
                                  core::PointerAction::Press, {}, 1);
    core::queueTouchPointerButton(window, 300, 38, core::PointerButton::Left,
                                  core::PointerAction::Release, {}, 1);
    frame();
    const int cursorBefore = state->cursor;
    const float beforeScroll = state->verticalScroll;
    core::queueTouchScrollInput(window, 120.0, 100.0, 0.0, -40.0);
    frame();
    check(near(state->verticalScroll, beforeScroll + 40.0, 0.5),
          "touch pan scrolls the editor 1:1 with the finger");
    check(state->cursor == cursorBefore && !Model::hasTextSelection(*state),
          "touch pan does not move the caret or select text");

    // Horizontal pixel pan works in no-wrap mode. Use a shorter viewport to
    // ensure horizontal overflow exists.
    runtime.shutdown();
    core::releaseInputQueue(window);
}

void verifyRuntimeScrollContainerTouch() {
    int windowTag = 0;
    const auto window = reinterpret_cast<core::window::Handle>(&windowTag);
    core::dsl::Runtime runtime;
    runtime.initialize();
    float observed = 0.0f;
    runtime.compose("touch-scroll-container", 300.0f, 200.0f,
                    [&](core::dsl::Ui& ui, const core::dsl::Screen&) {
        ui.stack("scroller")
            .position(10.0f, 10.0f)
            .size(200.0f, 120.0f)
            .scrollState("scroller", 0.0f, 500.0f, 30.0f)
            .onScrollOffsetChanged([&](float value) { observed = value; })
            .build();
    });
    core::queueTouchScrollInput(window, 60.0, 60.0, 0.0, -55.0);
    runtime.update(window, 0.0f, 1.0f, 1.0f);
    check(near(observed, 55.0, 0.01), "runtime scroll container follows touch pixel delta");
    runtime.shutdown();
    core::releaseInputQueue(window);
}

} // namespace

int main() {
    verifyGestureMath();
    verifyQueueContract();
    verifyWordRange();
    verifyEditorTouchBehavior();
    verifyRuntimeScrollContainerTouch();
    if (failures != 0) {
        std::cerr << failures << " touch input checks failed\n";
        return 1;
    }
    return 0;
}
