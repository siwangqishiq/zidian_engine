#include "zidian.h"

class TestCanvasTransformTriangles2 : public zidian::IGame {
public:
    virtual void onInit() override{
        zidian::Log::brown("game", "TestCanvasTransform2 init");
        zidian::RandomUtil::setRandomSeed(0);
    }

    float rotateAngles = 0.0f;

    virtual void onTick(float deltaTime) override{
        auto &render = zidian::Instance->getRender();
        auto &canvas = render->getCanvas();

        std::vector<glm::vec2> vertices = {
            {300.0f, 0.0f},
            {150.0f, 300.0f},
            {450.0f, 400.0f}
        };

        std::vector<glm::vec4> colors = {
            {1.0f, 0.0f, 0.0f ,0.0f},
            {0.0f, 1.0f, 0.0f ,1.0f},
            {0.0f, 0.0f, 1.0f ,0.0f}
        };
        
        canvas->save();
        canvas->rotate(rotateAngles , 150.0f, 200.0f);
        canvas->drawTriangles(vertices.data(), colors.data(), 3);
        canvas->restore();
        rotateAngles += 100.0f * deltaTime;
    }

    virtual void onDispose() override {
        zidian::Log::brown("game", "TestCanvasTransform dispose");
        zidian::AudioManager::getInstance()->dispose();
    }
};

void TestCanvasTransformTriangles2Case(){
    zidian::AppConfig config;
    config.name = "TestCanvasTransform";
    config.windowWidth = 1280;
    config.windowHeight = 720;
    config.isRecordLog = true;
    config.vsync = true;
    config.isFullScreen = false;
    config.clearColor = glm::vec4(0.0f, 0.0f , 0.0f , 1.0f);

    zidian::Application app;
    app.setGameObject(std::make_shared<TestCanvasTransformTriangles2>());
    app.init(config);
    app.execute();
}


