#pragma once

#include "renderer/canvas.h"
#include "renderer/render.h"
#include "renderer/geometry.h"

namespace zidian {
    class VkCanvas : public ICanvas{
    public:
        VkCanvas(Render &context);

        virtual void drawTriangle(glm::vec2 *vertices,Color4f color) override;

        virtual void drawTriangles(glm::vec2 *vertices,glm::vec4 *colors,const uint32_t vertexCount) override;

        virtual void drawRect(float left, float top, float width, float height, const Color4f color) override;

        virtual void drawCircle(float cx, float cy, float radius, const Color4f color) override;
        virtual void drawLines(glm::vec2 *points, uint32_t pointCount, float lineWidth, const Color4f color) override;
        virtual void drawLine(glm::vec2 start, glm::vec2 end,float lineWidth, const Color4f color) override;
        virtual void drawBezier2(glm::vec2 p0,glm::vec2 p1,glm::vec2 p2, float lineWidth, const Color4f color) override;
        virtual void drawBezier3(glm::vec2 p0,glm::vec2 p1,glm::vec2 p2, glm::vec2 p3, float lineWidth, const Color4f color) override;

        //绘制圆弧
        virtual void drawArc(
            glm::vec2 center, 
            float radius, 
            float beginAngleRad, 
            float endAngleRad,
            float lineWidth,
            const Color4f color) override;

        //绘制扇形
        virtual void drawFan(
            glm::vec2 center, 
            float radius, 
            float beginAngleRad, 
            float endAngleRad,
            const Color4f color) override;

        
        virtual void drawImage(std::shared_ptr<Image> image, 
            Rect srcRect, 
            Rect dstRect,
            uint8_t flipBits = FLIP_NONE_BIT) override;

        virtual void drawImage(std::shared_ptr<Image> image, 
            Rect srcRect, 
            Rect dstRect, 
            const Color4f color,
            uint8_t flipBits = FLIP_NONE_BIT) override;

        virtual void drawImage(std::shared_ptr<Image> image, 
            Rect srcRect, 
            Rect dstRect, 
            const Color4f color, 
            glm::vec2 rotateCenter, 
            float rotateDegree,
            uint8_t flipBits = FLIP_NONE_BIT) override;

        virtual void drawImage(std::shared_ptr<Image> image, 
            Rect srcRect, 
            Rect dstRect, 
            const Color4f color, 
            const glm::mat4 &matrix, 
            uint8_t flipBits = FLIP_NONE_BIT) override;

        virtual void drawSimpleRect(float left, float top, float width, float height, const Color4f color) override;
        virtual void drawSimpleTriangle(glm::vec2 p1, glm::vec2 p2, glm::vec2 p3, const Color4f color) override;
        virtual void drawSimpleCircle(glm::vec2 center, float radius, const Color4f color) override;
        
        virtual void drawCustomShader(CustomShaderPipelineId pid, float left, float top, float width, float height) override;

        virtual uint32_t addTransform(const glm::mat4& matrix) override;
        
        virtual void flush() override;

        virtual ~VkCanvas();

        virtual int getWidth() override;
        virtual int getHeight() override;
    private:
        Render &ctx;

        Geometry geometry;
    };
}


