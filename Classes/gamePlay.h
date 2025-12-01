#ifndef __GAMEPLAY_SCENE_H__
#define __GAMEPLAY_SCENE_H__

#include "cocos2d.h"
#include <proj.win32/ship.h>
#include <proj.win32/Laser.h>
#include <proj.win32/Enemy.h>
class gamePlay : public cocos2d::Scene
{
private:

    ship* _myShip = nullptr;
    cocos2d::Vector<Enemy*> _enemies;
    cocos2d::Vector<Laser*> _lasers;

    int _score = 0;
    cocos2d::Label* _scoreLabel = nullptr;

    void spawnEnemy(float dt);

    void checkCollisions();

    void gameOver();
    void gameWin();


public:
    static cocos2d::Scene* createScene();

    virtual bool init() override;
    virtual void update(float dt) override;
    void displayResult(const std::string& message);


    void addLaser(Laser* laser);

    cocos2d::Sprite* background1 = nullptr;
    cocos2d::Sprite* background2 = nullptr;
    float scrollSpeed = 200.0f;

    void menuCloseCallback(cocos2d::Ref* pSender);

    CREATE_FUNC(gamePlay);
};

#endif 