#ifndef __MAIN_MENU_SCENE_H__
#define __MAIN_MENU_SCENE_H__

#include "cocos2d.h"

class MainMenuScene : public cocos2d::Scene
{
public:
    // taoj scene
    static cocos2d::Scene* createScene();

    
    virtual bool init();

    // gọi hàm xử lý nút play
    void menuPlayCallback(cocos2d::Ref* pSender);

    // tương tự với nút âm thanh
    void menuSettingsCallback(cocos2d::Ref* pSender);

    
    CREATE_FUNC(MainMenuScene);
};

#endif 