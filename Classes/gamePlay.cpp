#include "gamePlay.h"
#include <proj.win32/ship.h>
#include <proj.win32/Laser.h>
#include <proj.win32/Enemy.h>


#include "audio/include/SimpleAudioEngine.h" 
using namespace CocosDenshion;


USING_NS_CC;

Scene* gamePlay::createScene()
{
    return gamePlay::create();
}

void gamePlay::addLaser(Laser* laser)
{
    _lasers.pushBack(laser);
}

//tạo hàm cho enemy, 
void gamePlay::spawnEnemy(float dt)
{
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    Enemy* newEnemy = Enemy::createEnemy();
    if (newEnemy)
    {
        // cái này tính toán vị trí xuất hiện của nó (xuất hiện ngẫu nhiên)
        float minX = origin.x + 50;
        float maxX = origin.x + visibleSize.width - 50;
        float randomX = CCRANDOM_0_1() * (maxX - minX) + minX;

        // cho nó bắt đầu từ phía trên màn hình rồi đi xuống từ từ
        newEnemy->setPosition(Vec2(randomX, origin.y + visibleSize.height + newEnemy->spriteEnemy->getContentSize().height));

        
        this->addChild(newEnemy, 1);
        _enemies.pushBack(newEnemy);
    }
}

// xử lý va chạm và tính điểm
void gamePlay::checkCollisions()
{
    cocos2d::Vector<Enemy*> enemiesToRemove;
    cocos2d::Vector<Laser*> lasersToRemove;

    
    for (ssize_t i = _lasers.size() - 1; i >= 0; i--)
    {
        Laser* laser = _lasers.at(i);
        //này lấy cái vùng va chạm của laser
        cocos2d::Rect laserBox = laser->getBoundingBox();
       
        for (ssize_t j = _enemies.size() - 1; j >= 0; j--)
        {
            Enemy* enemy = _enemies.at(j);
           

            cocos2d::Rect enemyBox = enemy->getBoundingBox();
            // kiểm tra va chạm
            if (laserBox.intersectsRect(enemyBox))
            {
                //nếu chạm thì tăng score và phát ra âm thanh
                SimpleAudioEngine::getInstance()->playEffect("audio/touching.mp3"); 
                _score++;
                _scoreLabel->setString(cocos2d::StringUtils::format("Score: %d", _score));

                enemiesToRemove.pushBack(enemy);
                lasersToRemove.pushBack(laser);

                break;
            }
        }
    }


    for (Enemy* enemy : enemiesToRemove)
    {
        enemy->removeFromParentAndCleanup(true);
        _enemies.eraseObject(enemy);
    }

    for (Laser* laser : lasersToRemove)
    {
        laser->removeFromParentAndCleanup(true);
        _lasers.eraseObject(laser);
    }


    if (_myShip) 
    {
        cocos2d::Rect shipBox = _myShip->getBoundingBox();

        for (Enemy* enemy : _enemies)
        {
            cocos2d::Rect enemyBox = enemy->getBoundingBox();

            // nếu chạm vào enemy
            if (shipBox.intersectsRect(enemyBox))
            {
                this->gameOver();
                return;
            }
        }
    }

    if (_score >= 10 && _scoreLabel)
    {
        this->gameWin();
    }

}


bool gamePlay::init()
{
    if (!Scene::init())
    {
        return false;
    }

    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    //tạo cái background cho nó
    background1 = Sprite::create("sprite/background.png");

    background2 = Sprite::create("sprite/background.png");

    if (background1 && background2)
    {
        Size bgSize = background1->getContentSize();
        float scaleFactor = visibleSize.width / bgSize.width;

        background1->setScale(scaleFactor);
        background2->setScale(scaleFactor);

        bgSize.height = background1->getContentSize().height * background1->getScaleY();
        float centerX = visibleSize.width / 2 + origin.x;

        background1->setPosition(Vec2(centerX, bgSize.height / 2 + origin.y));
        background2->setPosition(Vec2(centerX, bgSize.height / 2 + origin.y + bgSize.height));

        this->addChild(background1, 0);
        this->addChild(background2, 0);
    }

    _myShip = ship::createShip();
    if (_myShip)
    {
        _myShip->setPosition(Vec2(visibleSize.width / 2, visibleSize.height / 5));
        this->addChild(_myShip, 1);
    }

    // thêm cái UI score
    _scoreLabel = cocos2d::Label::createWithTTF("Score: 0", "fonts/Marker Felt.ttf", 36);
    if (_scoreLabel)
    {
        _scoreLabel->setAnchorPoint(Vec2(1, 1));
        _scoreLabel->setPosition(Vec2(origin.x + visibleSize.width - 20,
            origin.y + visibleSize.height - 20));
        this->addChild(_scoreLabel, 10);
    }


 
    this->scheduleUpdate();

    // tạo enemy sau mỗi 2 giây
    this->schedule(CC_SCHEDULE_SELECTOR(gamePlay::spawnEnemy), 2.0f);




    return true;
}

void gamePlay::update(float dt)
{
    Scene::update(dt);
    if (background1 && background2)
    {
        Size bgSize = background1->getContentSize() * background1->getScale();
        float distance = scrollSpeed * dt;

        background1->setPositionY(background1->getPositionY() - distance);
        background2->setPositionY(background2->getPositionY() - distance);

        if (background1->getPositionY() < -bgSize.height / 2)
        {
            background1->setPositionY(background2->getPositionY() + bgSize.height);
        }

        if (background2->getPositionY() < -bgSize.height / 2)
        {
            background2->setPositionY(background1->getPositionY() + bgSize.height);
        }
    }

    this->checkCollisions();
}

void gamePlay::displayResult(const std::string& message)
{
    // Dừng tất cả hành động 
    this->unscheduleAllCallbacks();
    this->pause();

    // lấy kích thước màn hình
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // thông báo kết quả
    auto resultLabel = cocos2d::Label::createWithTTF(message, "fonts/Marker Felt.ttf", 72);
    if (resultLabel)
    {
        resultLabel->setPosition(Vec2(origin.x + visibleSize.width / 2,
            origin.y + visibleSize.height / 2));
        this->addChild(resultLabel, 20); 
    }

    if (_myShip)
    {
        _myShip->removeFromParentAndCleanup(true);
        _myShip = nullptr;
    }

}

void gamePlay::gameOver()
{
    CCLOG("GAME OVER!");
    SimpleAudioEngine::getInstance()->stopBackgroundMusic(false);
    SimpleAudioEngine::getInstance()->playEffect("audio/game-over.mp3");
    this->displayResult("GAME OVER");
}

void gamePlay::gameWin()
{
    CCLOG("YOU WIN!");
    SimpleAudioEngine::getInstance()->stopBackgroundMusic(false);
    SimpleAudioEngine::getInstance()->playEffect("audio/win.mp3");
    this->displayResult("YOU WIN");
}