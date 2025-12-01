#include "MainMenuScene.h"
#include "gamePlay.h"
#include "audio/include/SimpleAudioEngine.h"

using namespace CocosDenshion;
USING_NS_CC;

Scene* MainMenuScene::createScene()
{
    return MainMenuScene::create();
}

bool MainMenuScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // thêm background cho nó
    auto background = Sprite::create("sprite/background.png");
    if (background)
    {
        background->setContentSize(visibleSize);
        background->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
        this->addChild(background, 0);
    }

    // tiêu đề cho game
    auto label = Label::createWithTTF("SPACE SHOOTER", "fonts/Marker Felt.ttf", 64);
    if (label)
    {
        label->setPosition(Vec2(origin.x + visibleSize.width / 2,
            origin.y + visibleSize.height - 100));
        this->addChild(label, 1);
    }

    //tạo nút bấm trong menu
    auto playItem = MenuItemImage::create(

        "sprite/play_normal.png",  
        "sprite/play_pressed.png", 
        CC_CALLBACK_1(MainMenuScene::menuPlayCallback, this));

    if (playItem)
    {
        playItem->setScale(0.4f);
        playItem->setPosition(Vec2(visibleSize.width / 2, visibleSize.height / 2 + 50));
    }


    //nút bật âm thanh
    auto soundOnItem = MenuItemImage::create(
        "sprite/sound_on.png",
        "sprite/sound_on.png"
    );

    //nút tắt âm thanh
    auto soundOffItem = MenuItemImage::create(
        "sprite/sound_off.png",
        "sprite/sound_off.png"
    );


    auto soundToggle = MenuItemToggle::createWithCallback(
        CC_CALLBACK_1(MainMenuScene::menuSettingsCallback, this),
        soundOnItem,   
        soundOffItem, 
        nullptr);     

    if (soundToggle)
    {
        soundToggle->setScale(0.3f);
        soundToggle->setPosition(Vec2(visibleSize.width / 2, visibleSize.height / 2 - 50));
    }


    auto exitItem = MenuItemImage::create(
        "CloseNormal.png",
        "CloseSelected.png",
        [](Ref* pSender) {
            Director::getInstance()->end();
        }
    );

    if (exitItem)
    {
        exitItem->setPosition(Vec2(visibleSize.width / 2, visibleSize.height / 2 - 150));
    }


    // tạo menu cho nhiều nút bấm
    auto menu = Menu::create(playItem, soundToggle, exitItem, nullptr);
    menu->setPosition(Vec2::ZERO); 
    this->addChild(menu, 2);

    SimpleAudioEngine::getInstance()->playBackgroundMusic("audio/menu_bgm.mp3", true);

    return true;
}



void MainMenuScene::menuSettingsCallback(Ref* pSender)
{
    CCLOG("Button Settings Pressed! Implement your sound options here.");
    
    MenuItemToggle* toggleItem = dynamic_cast<MenuItemToggle*>(pSender);
    SimpleAudioEngine::getInstance()->stopBackgroundMusic(false);

    if (toggleItem)
    {
        
        int currentIndex = toggleItem->getSelectedIndex();
        SimpleAudioEngine::getInstance()->stopBackgroundMusic(false);



        if (currentIndex == 0) 
        {
            CCLOG("Sound ON: BGM and Effects enabled.");
            
            SimpleAudioEngine::getInstance()->setBackgroundMusicVolume(0.1f);

           
            SimpleAudioEngine::getInstance()->setEffectsVolume(0.1f);

            SimpleAudioEngine::getInstance()->playBackgroundMusic("audio/menu_bgm.mp3", true);
        }
        else 
        {
            CCLOG("Sound OFF: BGM and Effects muted.");
            SimpleAudioEngine::getInstance()->setBackgroundMusicVolume(0.0f);

            //tắt âm
            SimpleAudioEngine::getInstance()->setEffectsVolume(0.0f);

            //SimpleAudioEngine::getInstance()->playBackgroundMusic("audio/menu_bgm.mp3", true);
        }


    }
}

void MainMenuScene::menuPlayCallback(Ref* pSender)
{
    SimpleAudioEngine::getInstance()->setBackgroundMusicVolume(0.1f);
    // chuyển sang màn hình game
    auto scene = gamePlay::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5f, scene));
}