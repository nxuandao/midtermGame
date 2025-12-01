//#ifndef SHIP_H
//#define SHIP_H
//
//#include "cocos2d.h"
//
//class ship : public cocos2d::Node
//{
//public:
//    // factory
//    static ship* createShip();
//
//    // init
//    virtual bool init() override;
//
//    // sprite con tàu (dùng con trỏ để dễ add/remove)
//    cocos2d::Sprite* spriteShip = nullptr;
//
//    CREATE_FUNC(ship);
//};
//
//#endif // SHIP_H


#ifndef SHIP_H
#define SHIP_H

#include "cocos2d.h"

class ship : public cocos2d::Node
{
public:
    static ship* createShip();

    virtual bool init() override;

    // sprite con tàu
    cocos2d::Sprite* spriteShip = nullptr;

    CREATE_FUNC(ship);


    // tạo và chạy animation
    void runShipAnimation();

    // cập nhật
    void update(float dt) override;

    void shootLaser();




    bool isKeyPressed[5] = { false }; 

    // đặt tốc độ di chuyển
    float moveSpeed = 300.0f;
};

#endif 