#ifndef __LASER_H__
#define __LASER_H__

#include "cocos2d.h"

class Laser : public cocos2d::Node
{
public:
   
    static Laser* createLaser();


    virtual bool init() override;


    void update(float dt) override;

    // sprite của laser
    cocos2d::Sprite* spriteLaser = nullptr;

    // tốc độ bắn
    float laserSpeed = 600.0f; 

    CREATE_FUNC(Laser);
};

#endif