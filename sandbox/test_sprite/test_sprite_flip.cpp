#include "zidian.h"

class TestSpriteFlip : public zidian::IGame {
public:
    std::shared_ptr<zidian::Image> splashImage;
    std::shared_ptr<zidian::Image> image1;

    float angleDegree = 0.0f;

    virtual void onInit() override{
        zidian::Log::brown("game", "TestSpriteFlip init");
        auto &render = zidian::Instance->getRender();
        splashImage = render->textureManager->loadImageByPath("images/gta6.jpg"); 
        // image1 = render->textureManager->loadImageByPath("images/test1.jpg");
        image1 = splashImage->buildSubImage(splashImage->width/2, splashImage->height / 2, splashImage->width/4, splashImage->height / 4);
    }

    virtual void onTick(float deltaTime) override{
        auto &render = zidian::Instance->getRender();
        auto &canvas = render->getCanvas();

        // zidian::Rect splashSrcRect = splashImage->getImageRect();
        // zidian::Rect splashDstRect{0.0f, 0.0f, static_cast<float>(canvas->getWidth()),  static_cast<float>(canvas->getHeight())};
        // canvas->drawImage(splashImage, splashSrcRect, splashDstRect, zidian::FLIP_HORIZONTAL_BIT | zidian::FLIP_VERTICAL_BIT);

        zidian::Rect srcRect = image1->getImageRect();
        zidian::Rect dstRect{0.0f, 0.0f, 300.0f, 300.0f};

        canvas->save();
        auto c = dstRect.center();
        // canvas->rotateWithDegree(angleDegree, c[0], c[1]);
        canvas->rotate(angleDegree, c[0], c[1]);
        canvas->drawImage(image1, srcRect, dstRect, zidian::FLIP_VERTICAL_BIT | zidian::FLIP_HORIZONTAL_BIT);
        // angleDegree += 1.0f;
        angleDegree += (zidian::PI / 180.0f);
        
        canvas->restore();
    }

    virtual void onDispose() override {
        zidian::Log::brown("game", "game dispose");
        splashImage = nullptr;
        image1 = nullptr;
        zidian::AudioManager::getInstance()->dispose();
    }
};

void TestSpriteFlipCase(){
    zidian::AppConfig config;
    config.name = "TestSpriteFlipCase";
    config.windowWidth = 1280;
    config.windowHeight = 720;
    config.isRecordLog = true;
    config.isFullScreen = false;
    config.clearColor = glm::vec4(0.0f, 0.0f , 0.0f , 1.0f);

    zidian::Application app;
    app.setGameObject(std::make_shared<TestSpriteFlip>());
    app.init(config);
    app.execute();
}


