#include "ship.h"
#include "Laser.h"
#include "gamePlay.h"

//thêm thư viện âm thanh
#include "audio/include/SimpleAudioEngine.h" 
using namespace CocosDenshion;


USING_NS_CC;

ship* ship::createShip()
{
    return ship::create();
}

bool ship::init()
{
    if (!Node::init())
    {
        return false;
    }


    // cái này là kiểm tra file hình
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("sprite/Sprite.plist", "sprite/sprite.png");

    // cái này là đặt cái hình đầu tiên
    spriteShip = Sprite::createWithSpriteFrameName("tile001.png");

    if (!spriteShip)
    {
        // check lỗi xem có tìm thấy hình hay ko
        CCLOGERROR("Failed to load sprite frame 'tile001.png'.");
        return false;
    }

    if (spriteShip)
    {
        spriteShip->setScale(2.0f);
        this->addChild(spriteShip);

        // cho nó chạy animation
        runShipAnimation();
    }


    // update
    this->scheduleUpdate();

    
    auto keyListener = EventListenerKeyboard::create();

    // xử lý lên xuống trái phải
    keyListener->onKeyPressed = [this](EventKeyboard::KeyCode keyCode, Event* event) {
        if (keyCode == EventKeyboard::KeyCode::KEY_UP_ARROW) this->isKeyPressed[0] = true;
        else if (keyCode == EventKeyboard::KeyCode::KEY_DOWN_ARROW) this->isKeyPressed[1] = true;
        else if (keyCode == EventKeyboard::KeyCode::KEY_LEFT_ARROW) this->isKeyPressed[2] = true;
        else if (keyCode == EventKeyboard::KeyCode::KEY_RIGHT_ARROW) this->isKeyPressed[3] = true;
        else if (keyCode == EventKeyboard::KeyCode::KEY_SPACE)
        {
            if (!this->isKeyPressed[4]) {
                this->shootLaser();
            }
            this->isKeyPressed[4] = true;
        }
        };

  
    keyListener->onKeyReleased = [this](EventKeyboard::KeyCode keyCode, Event* event) {
        if (keyCode == EventKeyboard::KeyCode::KEY_UP_ARROW) this->isKeyPressed[0] = false;
        else if (keyCode == EventKeyboard::KeyCode::KEY_DOWN_ARROW) this->isKeyPressed[1] = false;
        else if (keyCode == EventKeyboard::KeyCode::KEY_LEFT_ARROW) this->isKeyPressed[2] = false;
        else if (keyCode == EventKeyboard::KeyCode::KEY_RIGHT_ARROW) this->isKeyPressed[3] = false;
        else if (keyCode == EventKeyboard::KeyCode::KEY_SPACE) this->isKeyPressed[4] = false;
        };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyListener, this);

    return true;
}

void ship::runShipAnimation()
{
    Vector<SpriteFrame*> animFrames;
    animFrames.reserve(10);

    // cái này cho nó chạy hết tất cả các cái sprite để tạo animation cho nhân vật
    for (int i = 1; i <= 10; i++)
    {
      
        std::string frameName = StringUtils::format("tile%03d.png", i);
        SpriteFrame* frame = SpriteFrameCache::getInstance()->getSpriteFrameByName(frameName);
        if (frame)
        {
            animFrames.pushBack(frame);
        }
    }

    // cái này tạo thời gian chuyển đổi trong animation
    Animation* animation = Animation::createWithSpriteFrames(animFrames, 0.1f);

    
    Animate* animate = Animate::create(animation);

    
    spriteShip->runAction(RepeatForever::create(animate));
}

void ship::update(float dt)
{
    Vec2 currentPos = this->getPosition();
    Vec2 velocity = Vec2::ZERO;

    if (isKeyPressed[0]) 
    {
        velocity.y += moveSpeed;
    }
    if (isKeyPressed[1]) 
    {
        velocity.y -= moveSpeed;
    }
    if (isKeyPressed[2]) 
    {
        velocity.x -= moveSpeed;
    }
    if (isKeyPressed[3]) 
    {
        velocity.x += moveSpeed;
    }


    if (velocity.x != 0 && velocity.y != 0)
    {
        velocity = velocity.getNormalized() * moveSpeed;
    }


    Vec2 newPos = currentPos + velocity * dt;


    this->setPosition(newPos);
}


void ship::shootLaser()
{
    SimpleAudioEngine::getInstance()->playEffect("audio/laser.mp3");

    Laser* newLaser = Laser::createLaser();

    float horizontalOffset = 60.0f;

    float verticalOffset = this->spriteShip->getContentSize().height * this->spriteShip->getScaleY() / 2;

    Vec2 startPos = this->getPosition() + Vec2(
        horizontalOffset, 
        verticalOffset
    );

    newLaser->setPosition(startPos);
    this->getParent()->addChild(newLaser, 5);

    gamePlay* gameScene = dynamic_cast<gamePlay*>(Director::getInstance()->getRunningScene());
    if (gameScene)
    {
        gameScene->addLaser(newLaser);
    }
}
