#pragma once
#include <image.hpp>
#include <os.hpp>
#include "mainMenu.hpp"
#include "menuObjects.hpp"
#include <se_export.hpp>
#include <text.hpp>

class SE_EXPORT UpdateMenu : public Menu {
private:
  std::shared_ptr<Image> downloadBar = nullptr;
  std::unique_ptr<TextObject> loadingStateText;
  Timer deltaTime;
  bool renderBlocks = true;
private:
  ControlObject *updateControl = nullptr;
public:
  bool finishedUpdating = false;

public:
  UpdateMenu();
  ~UpdateMenu();

  void init() override;
  void render() override;
  void cleanup() override;
};
