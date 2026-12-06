#include "zidian.h"

class TestDrawFan : public zidian::IGame {
public:
    virtual void onInit() override{
        zidian::Log::brown("game", "game init");
    }
    
    virtual void onTick(float deltaTime) override{
        // test1(deltaTime);
        test2();
    }

    float fanAngle = 0.0f;
    
    void test1(float deltaTime){
        auto &render = zidian::Instance->getRender();
        auto &canvas = render->getCanvas();

        glm::vec2 center = {canvas->getWidth() / 2.0f, canvas->getHeight() / 2.0f};
        float radius = 100.0f;

        canvas->drawFan(center , radius, 0.0f, glm::radians(fanAngle), {0.0f, 0.0f, 1.0f, 1.0f});

        float arcStokenWidth = 30.0f;
        canvas->drawArc(center, radius + arcStokenWidth / 2.0f, 0.0f, 
            glm::radians(fanAngle), arcStokenWidth, {1.0f, 0.0f, 1.0f, 1.0f});

        fanAngle += 1.0f;
        if(fanAngle >= 360.0f){
            fanAngle = 0.0f;
        }
    }   

    void test2(){
        auto &render = zidian::Instance->getRender();
        auto &canvas = render->getCanvas();
        // 1. 90° 扇形：右 -> 上
        canvas->drawFan(
            glm::vec2(150.0f, 150.0f),
            100.0f,
            0.0f,
            glm::half_pi<float>(),
            glm::vec4(1.0f, 0.0f, 0.0f, 1.0f)
        );

        // 2. 180° 半圆：右 -> 左，经过上方
        canvas->drawFan(
            glm::vec2(400.0f, 150.0f),
            100.0f,
            0.0f,
            glm::pi<float>(),
            glm::vec4(0.0f, 1.0f, 0.0f, 1.0f)
        );

        // 3. 270° 扇形：右 -> 下，经过上方和左方
        canvas->drawFan(
            glm::vec2(650.0f, 150.0f),
            100.0f,
            0.0f,
            glm::pi<float>() * 1.5f,
            glm::vec4(0.0f, 0.0f, 1.0f, 1.0f)
        );

        // 4. 360° 完整圆形
        canvas->drawFan(
            glm::vec2(150.0f, 400.0f),
            100.0f,
            0.0f,
            glm::two_pi<float>(),
            glm::vec4(1.0f, 0.5f, 0.0f, 1.0f)
        );

        // 5. 45° 小扇形：右 -> 右上方
        canvas->drawFan(
            glm::vec2(400.0f, 400.0f),
            120.0f,
            0.0f,
            glm::quarter_pi<float>(),
            glm::vec4(1.0f, 0.0f, 1.0f, 1.0f)
        );

        // 6. 90° 扇形：上 -> 左
        canvas->drawFan(
            glm::vec2(650.0f, 400.0f),
            100.0f,
            glm::half_pi<float>(),
            glm::pi<float>(),
            glm::vec4(0.0f, 1.0f, 1.0f, 1.0f)
        );

        // 7. 非零起始角度：45° -> 225°
        canvas->drawFan(
            glm::vec2(150.0f, 650.0f),
            100.0f,
            glm::quarter_pi<float>(),
            glm::pi<float>() * 1.25f,
            glm::vec4(0.8f, 0.4f, 0.2f, 1.0f)
        );

        // 8. 顺时针方向验证：右 -> 下
        canvas->drawFan(
            glm::vec2(400.0f, 650.0f),
            100.0f,
            0.0f,
            -glm::half_pi<float>(),
            glm::vec4(0.4f, 0.8f, 0.4f, 1.0f)
        );

        // 9. 小半径完整圆形
        canvas->drawFan(
            glm::vec2(650.0f, 650.0f),
            20.0f,
            0.0f,
            glm::two_pi<float>(),
            glm::vec4(0.4f, 0.4f, 0.9f, 1.0f)
        );
    }

    virtual void onDispose() override {
        zidian::Log::brown("game", "game dispose");
    }
};


void TestDrawFanCase(){
    zidian::AppConfig config;
    config.name = "Test Draw Fan";
    config.windowWidth = 1280;
    config.windowHeight = 800;
    config.clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
    config.vsync = true;
    config.isRecordLog = true;
    config.isFullScreen = false;

    zidian::Application app;
    app.setGameObject(std::make_shared<TestDrawFan>());
    app.init(config);
    app.execute();
}




