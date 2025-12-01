#include "Laser.h"

USING_NS_CC;

Laser* Laser::createLaser()
{
    return Laser::create();
}

bool Laser::init()
{
    if (!Node::init())
    {
        return false;
    }

    // tạo sprite của laser 
    spriteLaser = Sprite::create("sprite/lazer.png");

    if (!spriteLaser)
    {
        CCLOGERROR("Failed to load laser sprite: sprite/lazer.png");
        return false;
    }

    spriteLaser->setScale(0.5f);
    this->addChild(spriteLaser);

    Size scaledSize = spriteLaser->getContentSize();
    scaledSize.width *= spriteLaser->getScaleX();
    scaledSize.height *= spriteLaser->getScaleY();
    this->setContentSize(scaledSize);

    this->setAnchorPoint(Vec2(0.5f, 0.5f));


    this->scheduleUpdate();

    return true;
}

void Laser::update(float dt)
{
    // lấy vị trí của nó
    Vec2 currentPos = this->getPosition();

    // hướng di chuyển là theo phương thẳng đứng
    float distance = laserSpeed * dt;
    Vec2 newPos = currentPos + Vec2(0, distance);

    this->setPosition(newPos);

    // check nếu nó chạy ra khỏi màn hình thì xóa nó
    if (newPos.y > Director::getInstance()->getVisibleSize().height)
    {
        this->removeFromParentAndCleanup(true);
    }
}