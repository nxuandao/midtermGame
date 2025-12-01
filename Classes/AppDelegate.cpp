#include "AppDelegate.h"
#include "gamePlay.h"
#include <proj.win32/MainMenuScene.h>

USING_NS_CC;

AppDelegate::AppDelegate() {}

AppDelegate::~AppDelegate() {}

void AppDelegate::initGLContextAttrs()
{
    GLContextAttrs glContextAttrs = { 8, 8, 8, 8, 24, 8, 0 };
    GLView::setGLContextAttrs(glContextAttrs);
}

bool AppDelegate::applicationDidFinishLaunching()
{
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();

    if (!glview)
    {
        glview = GLViewImpl::createWithRect("SPACE SHOOTER", Rect(0, 0, 800, 600));
        director->setOpenGLView(glview);
    }

    // Bật FPS (muốn tắt thì set false)
    director->setDisplayStats(true);

    // 60fps
    director->setAnimationInterval(1.0f / 60);

    // Thiết lập resolution đơn giản
    glview->setDesignResolutionSize(800, 600, ResolutionPolicy::NO_BORDER);

    // Chạy Scene đầu tiên
    //director->runWithScene(HelloWorld::createScene());
    director->runWithScene(MainMenuScene::createScene());

    return true;
}

void AppDelegate::applicationDidEnterBackground()
{
    Director::getInstance()->stopAnimation();
}

void AppDelegate::applicationWillEnterForeground()
{
    Director::getInstance()->startAnimation();
}
