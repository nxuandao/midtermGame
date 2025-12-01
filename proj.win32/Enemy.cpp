#include "Enemy.h"

USING_NS_CC;

Enemy* Enemy::createEnemy()
{
    return Enemy::create();
}

bool Enemy::init()
{
    if (!Node::init())
    {
        return false;
    }

    // load sprite
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("sprite/enemy.plist", "sprite/enemy.png");

    // tạo sprite mặc định cho enemy
    spriteEnemy = Sprite::createWithSpriteFrameName("enemy01.png");

    if (!spriteEnemy)
    {
        CCLOGERROR("Failed to load enemy sprite: sprite/enemy01.png");
        return false;
    }

    spriteEnemy->setScale(2.0f);
    this->addChild(spriteEnemy);


    Size scaledSize = spriteEnemy->getContentSize();
    scaledSize.width *= spriteEnemy->getScaleX();
    scaledSize.height *= spriteEnemy->getScaleY();
    this->setContentSize(scaledSize);

    this->setAnchorPoint(Vec2(0.5f, 0.5f));

    // chạy animation cho enemy
    this->runEnemyAnimation();

    this->scheduleUpdate();

    return true;
}

void Enemy::runEnemyAnimation()
{
    Vector<SpriteFrame*> animFrames;
    animFrames.reserve(10);

    for (int i = 1; i <= 2; i++)
    {
        std::string frameName = StringUtils::format("enemy%02d.png", i);
        SpriteFrame* frame = SpriteFrameCache::getInstance()->getSpriteFrameByName(frameName);

        if (frame)
        {
            animFrames.pushBack(frame);
        }
        else
        {
            CCLOG("Missing frame: %s", frameName.c_str());
        }
    }

    if (animFrames.empty())
    {
        CCLOGERROR("Enemy animation frames not found!");
        return;
    }

    // animation này đổi sau 0.1s
    Animation* animation = Animation::createWithSpriteFrames(animFrames, 0.1f);
    Animate* animate = Animate::create(animation);

    // cho nó lặp liên tục
    spriteEnemy->runAction(RepeatForever::create(animate));
}

void Enemy::update(float dt)
{
    Vec2 currentPos = this->getPosition();

    float distance = enemySpeed * dt;
    Vec2 newPos = currentPos - Vec2(0, distance);

    this->setPosition(newPos);

    // xoá enemy nếu ra khỏi màn hình
    if (newPos.y < -this->spriteEnemy->getContentSize().height)
    {
        this->removeFromParentAndCleanup(true);
    }
}
