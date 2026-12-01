#include "updateMenu.hpp"
#include <input.hpp>
#include "image.hpp"

#include <algorithm>
#include <memory>
#include <renderer.hpp>
#include <string>
#include <unzip.hpp>

UpdateMenu::UpdateMenu() {
    init();
}

UpdateMenu::~UpdateMenu() {
    cleanup();
}

void UpdateMenu::init() {
    auto loadDownloadBar = [&]() -> std::shared_ptr<Image> {
        auto image = createImageFromFile("gfx/menu/downloadBar.svg", false);
        if (!image.has_value()) {
            renderBlocks = false;
            return nullptr;
        }
        return image.value();
    };

    downloadBar = loadDownloadBar();

    // control = new ControlObject();

    loadingStateText = createTextObject("", 0, 0);
    if (loadingStateText) loadingStateText->setCenterAligned(true);
    deltaTime.start();

    Input::applyControls();
}
void UpdateMenu::render() {
    // Input::init();
    float delta = deltaTime.getTimeMs() / 1000.0f;
    if (delta <= 0.001f) delta = 1.0f / 60.0f;
    deltaTime.start();
    const float lerpSpeed = std::min(1.0f, 12.0f * delta);

    const auto held = [](const char *key) {
        return std::find(Input::inputKeys.begin(), Input::inputKeys.end(), key) != Input::inputKeys.end();
    };

    if (held("a")) {
        finishedUpdating = true;
    }

    Render::beginFrame(0, 88, 58, 88);
    Render::beginFrame(1, 88, 58, 88);

    if (renderBlocks) {
        constexpr float blockScale = 0.5f;

        // Left-align the blocks as a group, and center that group on screen.
        const float db_w = downloadBar->getWidth();
        const float db_h = downloadBar->getHeight();
        const float db_left = (Render::getWidth() - db_w) / 2.0f;
        const float db_top = (Render::getHeight() - db_h) / 2.0f;

        // Images are rendered centered, so offset each by half its own width.
        ImageRenderParams p_db = {
            .x = db_left + db_w / 2.0f,
            .y = db_top + db_h / 2.0f,
            .scale = blockScale,
            .centered = true};

        downloadBar->render(p_db);
    }

    loadingStateText->setText(Unzip::getLoadingState());
    loadingStateText->render(Render::getWidth() / 2, Render::getHeight() * 0.8);

    Render::endFrame();
}

void UpdateMenu::cleanup() {
    loadingStateText->render(Render::getWidth() / 2, Render::getHeight() * 0.8);

    Render::beginFrame(0, 88, 58, 88);
    Render::beginFrame(1, 88, 58, 88);

    Render::endFrame();

    downloadBar.reset();
    loadingStateText.reset();
}