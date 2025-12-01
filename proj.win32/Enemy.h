#ifndef __ENEMY_H__
#define __ENEMY_H__

#include "cocos2d.h"

class Enemy : public cocos2d::Node
{
public:
    // tạo đối tượng enemy
    static Enemy* createEnemy();

    virtual bool init() override;

    void runEnemyAnimation();

    // update vị trí di chuyển của nó
    void update(float dt) override;

    
    cocos2d::Sprite* spriteEnemy = nullptr;

    // tốc độ di chuyển
    float enemySpeed = 150.0f;

    CREATE_FUNC(Enemy);
};

#endif 