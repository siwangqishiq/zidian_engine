#include "zidian.h"

class TestDrawArc : public zidian::IGame {
public:
    virtual void onInit() override{
        zidian::Log::brown("game", "game init");
    }
    
    virtual void onTick(float deltaTime) override{
        // test1();
        // test2();
        testLoadingProgress(deltaTime);
    }

    float rotateAngleSpeed = 6.0f;
    float currentRotateAngle = 0.0f;
    float arcLength = 0.0f;
    float totalTime = 0.0f;

    void testLoadingProgress(float deltaTime){
        auto &render = zidian::Instance->getRender();
        auto &canvas = render->getCanvas();

        arcLength = zidian::HALF_PI * glm::sin(2.0f * totalTime) + zidian::PI;
        
        glm::vec2 center = {canvas->getWidth()/2.0f, canvas->getHeight() / 2.0f};
        canvas->save();
        canvas->rotate(currentRotateAngle, center[0], center[1]);
        canvas->drawArc(center, 100.0f, 0.0f, arcLength, 20.0f, {1.0f, 1.0f, 1.0f , 1.0f});
        canvas->restore();
        currentRotateAngle += rotateAngleSpeed * deltaTime;
        totalTime += deltaTime;
    }

    virtual void onDispose() override {
        zidian::Log::brown("game", "game dispose");
    }

    void test1(){
        auto &render = zidian::Instance->getRender();
        auto &canvas = render->getCanvas();
        
        // 1. 90° 圆弧
        canvas->drawArc(
            glm::vec2(150.0f, 150.0f),
            80.0f,
            0.0f,
            zidian::HALF_PI,
            5.0f,
            zidian::Color4f(1.0f, 0.0f, 0.0f, 1.0f)
        );

        // 2. 180° 圆弧
        canvas->drawArc(
            glm::vec2(350.0f, 150.0f),
            80.0f,
            0.0f,
            zidian::PI,
            10.0f,
            zidian::Color4f(0.0f, 1.0f, 0.0f, 1.0f)
        );

        // 3. 270° 圆弧
        canvas->drawArc(
            glm::vec2(550.0f, 150.0f),
            80.0f,
            0.0f,
            zidian::PI * 1.5f,
            15.0f,
            zidian::Color4f(0.0f, 0.0f, 1.0f, 1.0f)
        );

        // 4. 360° 完整圆环
        canvas->drawArc(
            glm::vec2(750.0f, 150.0f),
            80.0f,
            0.0f,
            zidian::TWO_PI,
            8.0f,
            zidian::Color4f(1.0f, 0.5f, 0.0f, 1.0f)
        );
    }

    void test2(){
        auto &render = zidian::Instance->getRender();
        auto &canvas = render->getCanvas();

        // 5. 顺时针圆弧
        canvas->drawArc(
            glm::vec2(150.0f, 400.0f),
            80.0f,
            0.0f,
            -zidian::HALF_PI,
            8.0f,
            zidian::Color4f(1.0f, 0.0f, 1.0f, 1.0f)
        );

        // 6. 非零起始角度
        canvas->drawArc(
            glm::vec2(350.0f, 400.0f),
            80.0f,
            glm::radians(45.0f),
            glm::radians(225.0f),
            8.0f,
            zidian::Color4f(0.0f, 1.0f, 1.0f, 1.0f)
        );

        // 7. 跨越 2π 的圆弧
        canvas->drawArc(
            glm::vec2(550.0f, 400.0f),
            80.0f,
            glm::radians(300.0f),
            glm::radians(420.0f),
            8.0f,
            zidian::Color4f(1.0f, 1.0f, 0.0f, 1.0f)
        );

        // 8. 超粗线宽
        canvas->drawArc(
            glm::vec2(750.0f, 400.0f),
            80.0f,
            0.0f,
            zidian::PI,
            40.0f,
            zidian::Color4f(0.8f, 0.4f, 0.2f, 1.0f)
        );
    }
};


void TestDrawArcCase(){
    zidian::AppConfig config;
    config.name = "Test Draw Lines";
    config.windowWidth = 1280;
    config.windowHeight = 800;
    config.clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
    config.vsync = true;
    config.isRecordLog = true;
    config.isFullScreen = false;

    zidian::Application app;
    app.setGameObject(std::make_shared<TestDrawArc>());
    app.init(config);
    app.execute();
}




