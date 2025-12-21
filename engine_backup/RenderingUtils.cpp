/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    RENDERING UTILITIES ENGINE COMPONENT                      ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • High-performance double buffering system                               ║
 * ║  • Advanced color blending with multiple blend modes                        ║
 * ║  • Anti-aliased drawing primitives                                        ║
 * ║  • Efficient batch rendering system                                      ║
 * ║  • Optimized glow effect algorithms                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "RenderingUtils.h"
#include <algorithm>
#include <cmath>

RenderingUtils::RenderingUtils(int width, int height)
    : screenWidth(width), screenHeight(height), lcd(nullptr),
      doubleBufferEnabled(false), batching(false) {

    drawingConfig = getDefaultDrawingConfig();
}

void RenderingUtils::begin(TFT_eSPI& lcdRef) {
    lcd = &lcdRef;
    initDoubleBuffer();
}

bool RenderingUtils::initDoubleBuffer() {
    if (!lcd) return false;

    // Create sprite for back buffer
    backBuffer.setColorDepth(16);
    backBuffer.createSprite(screenWidth, screenHeight);
    backBuffer.setSwapBytes(true);

    doubleBufferEnabled = true;
    return true;
}

TFT_eSprite& RenderingUtils::getBackBuffer() {
    return backBuffer;
}

void RenderingUtils::swapBuffers() {
    if (!doubleBufferEnabled) return;

    backBuffer.pushSprite(0, 0);
}

void RenderingUtils::clearBackBuffer(uint16_t color) {
    if (doubleBufferEnabled) {
        backBuffer.fillSprite(color);
    } else if (lcd) {
        lcd->fillScreen(color);
    }
}

void RenderingUtils::beginBatch() {
    batching = true;
    batchOperations.clear();
}

void RenderingUtils::endBatch() {
    if (batching) {
        executeBatch();
        batching = false;
        batchOperations.clear();
    }
}

void RenderingUtils::batchDrawLine(int x1, int y1, int x2, int y2, uint16_t color, float width) {
    if (!batching) {
        if (doubleBufferEnabled) {
            if (drawingConfig.antiAliasing) {
                drawAntiAliasedLine(backBuffer, x1, y1, x2, y2, color, width);
            } else {
                backBuffer.drawWideLine(x1, y1, x2, y2, (int)width, color);
            }
        } else if (lcd) {
            if (drawingConfig.antiAliasing) {
                drawAntiAliasedLine(*lcd, x1, y1, x2, y2, color, width);
            } else {
                lcd->drawWideLine(x1, y1, x2, y2, (int)width, color);
            }
        }
        return;
    }

    BatchOperation op;
    op.type = BatchOperation::BATCH_LINE;
    op.data.line = {x1, y1, x2, y2};
    op.color = color;
    op.opacity = 1.0f;
    op.filled = false;

    batchOperations.push_back(op);
}

void RenderingUtils::batchDrawRect(int x, int y, int width, int height, uint16_t color, uint16_t fillColor) {
    if (!batching) {
        if (doubleBufferEnabled) {
            backBuffer.drawRect(x, y, width, height, color);
            if (fillColor != 0xFFFF) {
                backBuffer.fillRect(x + 1, y + 1, width - 2, height - 2, fillColor);
            }
        } else if (lcd) {
            lcd->drawRect(x, y, width, height, color);
            if (fillColor != 0xFFFF) {
                lcd->fillRect(x + 1, y + 1, width - 2, height - 2, fillColor);
            }
        }
        return;
    }

    BatchOperation op;
    op.type = BatchOperation::BATCH_RECT;
    op.data.rect = {x, y, width, height};
    op.color = color;
    op.secondaryColor = fillColor;
    op.opacity = 1.0f;
    op.filled = (fillColor != 0xFFFF);

    batchOperations.push_back(op);
}

void RenderingUtils::batchDrawCircle(int x, int y, int radius, uint16_t color, uint16_t fillColor) {
    if (!batching) {
        if (drawingConfig.antiAliasing) {
            drawSmoothCircle(doubleBufferEnabled ? backBuffer : *lcd, x, y, radius, color, fillColor != 0xFFFF);
        } else {
            if (doubleBufferEnabled) {
                backBuffer.drawCircle(x, y, radius, color);
                if (fillColor != 0xFFFF) {
                    backBuffer.fillCircle(x, y, radius - 1, fillColor);
                }
            } else if (lcd) {
                lcd->drawCircle(x, y, radius, color);
                if (fillColor != 0xFFFF) {
                    lcd->fillCircle(x, y, radius - 1, fillColor);
                }
            }
        }
        return;
    }

    BatchOperation op;
    op.type = BatchOperation::BATCH_CIRCLE;
    op.data.circle = {x, y, radius};
    op.color = color;
    op.secondaryColor = fillColor;
    op.opacity = 1.0f;
    op.filled = (fillColor != 0xFFFF);

    batchOperations.push_back(op);
}

void RenderingUtils::executeBatch() {
    TFT_eSprite& target = doubleBufferEnabled ? backBuffer : *lcd;

    for (const auto& op : batchOperations) {
        switch (op.type) {
            case BatchOperation::BATCH_LINE: {
                if (drawingConfig.antiAliasing) {
                    drawAntiAliasedLine(target, op.data.line.x1, op.data.line.y1,
                                     op.data.line.x2, op.data.line.y2, op.color, drawingConfig.strokeWidth);
                } else {
                    target.drawWideLine(op.data.line.x1, op.data.line.y1,
                                      op.data.line.x2, op.data.line.y2,
                                      (int)drawingConfig.strokeWidth, op.color);
                }
                break;
            }

            case BatchOperation::BATCH_RECT: {
                target.drawRect(op.data.rect.x, op.data.rect.y,
                              op.data.rect.w, op.data.rect.h, op.color);
                if (op.filled) {
                    target.fillRect(op.data.rect.x + 1, op.data.rect.y + 1,
                                  op.data.rect.w - 2, op.data.rect.h - 2, op.secondaryColor);
                }
                break;
            }

            case BatchOperation::BATCH_CIRCLE: {
                if (drawingConfig.antiAliasing) {
                    drawSmoothCircle(target, op.data.circle.x, op.data.circle.y,
                                   op.data.circle.r, op.color, op.filled);
                } else {
                    target.drawCircle(op.data.circle.x, op.data.circle.y,
                                    op.data.circle.r, op.color);
                    if (op.filled) {
                        target.fillCircle(op.data.circle.x, op.data.circle.y,
                                        op.data.circle.r - 1, op.secondaryColor);
                    }
                }
                break;
            }

            default:
                break;
        }
    }
}

uint16_t RenderingUtils::blendColors(uint16_t color1, uint16_t color2, float t, BlendMode blendMode) {
    if (t <= 0.0f) return color1;
    if (t >= 1.0f) return color2;

    // Extract RGB components from color1
    uint8_t r1 = (color1 >> 11) & 0x1F;
    uint8_t g1 = (color1 >> 5) & 0x3F;
    uint8_t b1 = color1 & 0x1F;

    // Extract RGB components from color2
    uint8_t r2 = (color2 >> 11) & 0x1F;
    uint8_t g2 = (color2 >> 5) & 0x3F;
    uint8_t b2 = color2 & 0x1F;

    // Convert to 0-255 range for blending
    uint8_t r1_8 = (r1 << 3) | (r1 >> 2);
    uint8_t g1_8 = (g1 << 2) | (g1 >> 4);
    uint8_t b1_8 = (b1 << 3) | (b1 >> 2);

    uint8_t r2_8 = (r2 << 3) | (r2 >> 2);
    uint8_t g2_8 = (g2 << 2) | (g2 >> 4);
    uint8_t b2_8 = (b2 << 3) | (b2 >> 2);

    uint8_t r, g, b;

    switch (blendMode) {
        case BLEND_NORMAL:
            r = r1_8 + (uint8_t)((r2_8 - r1_8) * t);
            g = g1_8 + (uint8_t)((g2_8 - g1_8) * t);
            b = b1_8 + (uint8_t)((b2_8 - b1_8) * t);
            break;

        case BLEND_MULTIPLY:
            r = (r1_8 * r2_8) / 255;
            g = (g1_8 * g2_8) / 255;
            b = (b1_8 * b2_8) / 255;
            break;

        case BLEND_SCREEN:
            r = 255 - ((255 - r1_8) * (255 - r2_8)) / 255;
            g = 255 - ((255 - g1_8) * (255 - g2_8)) / 255;
            b = 255 - ((255 - b1_8) * (255 - b2_8)) / 255;
            break;

        case BLEND_ADD:
            r = std::min(255, (int)(r1_8 + r2_8 * t));
            g = std::min(255, (int)(g1_8 + g2_8 * t));
            b = std::min(255, (int)(b1_8 + b2_8 * t));
            break;

        default:
            // Default to normal blending
            r = r1_8 + (uint8_t)((r2_8 - r1_8) * t);
            g = g1_8 + (uint8_t)((g2_8 - g1_8) * t);
            b = b1_8 + (uint8_t)((b2_8 - b1_8) * t);
            break;
    }

    // Convert back to RGB565
    return packRGB(r >> 3, g >> 2, b >> 3);
}

void RenderingUtils::drawGradient(TFT_eSprite& sprite, uint16_t topColor, uint16_t bottomColor,
                                 GradientDirection direction, int x, int y, int radius) {
    switch (direction) {
        case GRADIENT_VERTICAL: {
            for (int py = 0; py < screenHeight; py++) {
                float ratio = (float)py / screenHeight;
                uint16_t color = blendColors(topColor, bottomColor, ratio, BLEND_NORMAL);
                sprite.drawFastHLine(0, py, screenWidth, color);
            }
            break;
        }

        case GRADIENT_HORIZONTAL: {
            for (int px = 0; px < screenWidth; px++) {
                float ratio = (float)px / screenWidth;
                uint16_t color = blendColors(topColor, bottomColor, ratio, BLEND_NORMAL);
                sprite.drawFastVLine(px, 0, screenHeight, color);
            }
            break;
        }

        case GRADIENT_DIAGONAL: {
            for (int py = 0; py < screenHeight; py++) {
                for (int px = 0; px < screenWidth; px++) {
                    float ratio = ((float)px + (float)py) / (screenWidth + screenHeight);
                    uint16_t color = blendColors(topColor, bottomColor, ratio, BLEND_NORMAL);
                    sprite.drawPixel(px, py, color);
                }
            }
            break;
        }

        case GRADIENT_RADIAL: {
            if (radius == 0) radius = std::min(screenWidth, screenHeight) / 2;

            for (int py = 0; py < screenHeight; py++) {
                for (int px = 0; px < screenWidth; px++) {
                    float distance = getDistance(x, y, (float)px, (float)py);
                    float ratio = std::min(1.0f, distance / radius);
                    uint16_t color = blendColors(topColor, bottomColor, ratio, BLEND_NORMAL);
                    sprite.drawPixel(px, py, color);
                }
            }
            break;
        }
    }
}

void RenderingUtils::drawGlow(TFT_eSprite& sprite, int centerX, int centerY, int radius,
                              uint16_t color, float intensity, int layers) {
    for (int layer = layers; layer >= 0; layer--) {
        float layerRadius = radius + layer * 3;
        float layerIntensity = (layers - layer) / (float)layers * intensity;
        uint16_t glowColor = calculateDistanceColor(color, 0, (float)layers, layerIntensity);

        drawSmoothCircle(sprite, centerX, centerY, (int)layerRadius, glowColor, true);
    }
}

void RenderingUtils::drawAntiAliasedLine(TFT_eSprite& sprite, int x1, int y1, int x2, int y2,
                                         uint16_t color, float width) {
    if (width <= 1.0f) {
        drawWuLine(sprite, (float)x1, (float)y1, (float)x2, (float)y2, color);
    } else {
        // Draw multiple anti-aliased lines for thickness
        float offset = (width - 1.0f) / 2.0f;
        for (int i = 0; i < (int)width; i++) {
            float lineX1 = x1 + (i - offset);
            float lineY1 = y1;
            float lineX2 = x2 + (i - offset);
            float lineY2 = y2;
            drawWuLine(sprite, lineX1, lineY1, lineX2, lineY2, color, 1.0f);
        }
    }
}

void RenderingUtils::drawRoundedRect(TFT_eSprite& sprite, int x, int y, int width, int height,
                                     int radius, uint16_t color, uint16_t fillColor) {
    if (radius > width / 2) radius = width / 2;
    if (radius > height / 2) radius = height / 2;

    // Draw main rectangle
    if (fillColor != 0xFFFF) {
        sprite.fillRect(x + radius, y, width - 2 * radius, height, fillColor);
        sprite.fillRect(x, y + radius, width, height - 2 * radius, fillColor);
    }

    // Draw corners
    if (drawingConfig.antiAliasing) {
        drawSmoothCircle(sprite, x + radius, y + radius, radius, color, true);
        drawSmoothCircle(sprite, x + width - radius - 1, y + radius, radius, color, true);
        drawSmoothCircle(sprite, x + radius, y + height - radius - 1, radius, color, true);
        drawSmoothCircle(sprite, x + width - radius - 1, y + height - radius - 1, radius, color, true);
    } else {
        sprite.drawCircle(x + radius, y + radius, radius, color);
        sprite.drawCircle(x + width - radius - 1, y + radius, radius, color);
        sprite.drawCircle(x + radius, y + height - radius - 1, radius, color);
        sprite.drawCircle(x + width - radius - 1, y + height - radius - 1, radius, color);
    }

    // Draw edges
    sprite.drawFastHLine(x + radius, y, width - 2 * radius, color);
    sprite.drawFastHLine(x + radius, y + height - 1, width - 2 * radius, color);
    sprite.drawFastVLine(x, y + radius, height - 2 * radius, color);
    sprite.drawFastVLine(x + width - 1, y + radius, height - 2 * radius, color);
}

void RenderingUtils::drawSmoothCircle(TFT_eSprite& sprite, int centerX, int centerY, int radius,
                                     uint16_t color, bool filled) {
    drawCircleMidpoint(sprite, centerX, centerY, radius, color, filled);
}

void RenderingUtils::drawGlowX(TFT_eSprite& sprite, int centerX, int centerY, int size,
                              uint16_t color, uint16_t glowColor, float intensity, int thickness) {
    // Draw glow layers
    for (int g = 6; g >= 0; g--) {
        float glowAlpha = (6 - g) / 6.0f * intensity;
        uint16_t currentGlowColor = blendColors(color, glowColor, glowAlpha);

        int offset = size + g * 2;
        for (int w = -thickness; w <= thickness; w++) {
            sprite.drawLine(centerX - offset + w, centerY - offset,
                          centerX + offset + w, centerY + offset, currentGlowColor);
            sprite.drawLine(centerX + offset + w, centerY - offset,
                          centerX - offset + w, centerY + offset, currentGlowColor);
        }
    }

    // Draw main X
    for (int w = -thickness; w <= thickness; w++) {
        sprite.drawLine(centerX - size + w, centerY - size,
                      centerX + size + w, centerY + size, color);
        sprite.drawLine(centerX + size + w, centerY - size,
                      centerX - size + w, centerY + size, color);
    }
}

void RenderingUtils::drawGlowO(TFT_eSprite& sprite, int centerX, int centerY, int radius,
                              uint16_t color, uint16_t glowColor, float intensity, int thickness) {
    // Draw glow layers
    for (int g = 6; g >= 0; g--) {
        float glowAlpha = (6 - g) / 6.0f * intensity * 0.7f;
        uint16_t currentGlowColor = blendColors(color, glowColor, glowAlpha);
        sprite.drawCircle(centerX, centerY, radius + g * 2, currentGlowColor);
    }

    // Draw main O with thickness
    for (int r = radius - thickness; r <= radius + thickness; r++) {
        if (r >= 0) {
            sprite.drawCircle(centerX, centerY, r, color);
        }
    }
}

void RenderingUtils::setDrawingConfig(const DrawingConfig& config) {
    drawingConfig = config;
}

const DrawingConfig& RenderingUtils::getDrawingConfig() {
    return drawingConfig;
}

void RenderingUtils::setBlendMode(BlendMode blendMode) {
    drawingConfig.blendMode = blendMode;
}

BlendMode RenderingUtils::getBlendMode() {
    return drawingConfig.blendMode;
}

void RenderingUtils::setAntiAliasing(bool enabled) {
    drawingConfig.antiAliasing = enabled;
}

bool RenderingUtils::isAntiAliasingEnabled() {
    return drawingConfig.antiAliasing;
}

uint16_t RenderingUtils::calculateDistanceColor(uint16_t baseColor, float distance,
                                                float maxDistance, float intensity) {
    if (distance >= maxDistance) return baseColor;
    if (distance <= 0) return baseColor;

    float factor = 1.0f - (distance / maxDistance);
    factor = std::pow(factor, 2.0f); // Quadratic falloff
    factor *= intensity;

    return blendColors(baseColor, baseColor, factor, BLEND_NORMAL);
}

void RenderingUtils::extractRGB(uint16_t color, uint8_t& r, uint8_t& g, uint8_t& b) {
    r = (color >> 11) & 0x1F;
    g = (color >> 5) & 0x3F;
    b = color & 0x1F;
}

uint16_t RenderingUtils::packRGB(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0x1F) << 11) | ((g & 0x3F) << 5) | (b & 0x1F);
}

uint16_t RenderingUtils::rgb888to565(uint8_t r, uint8_t g, uint8_t b) {
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

void RenderingUtils::rgb565to888(uint16_t color, uint8_t& r, uint8_t& g, uint8_t& b) {
    r = ((color >> 11) & 0x1F) << 3;
    g = ((color >> 5) & 0x3F) << 2;
    b = (color & 0x1F) << 3;
}

DrawingConfig RenderingUtils::getDefaultDrawingConfig() {
    DrawingConfig config;
    config.blendMode = BLEND_NORMAL;
    config.antiAliasing = true;
    config.strokeWidth = 1.0f;
    config.strokeColor = TFT_WHITE;
    config.fillColor = TFT_BLACK;
    config.smoothLines = true;
    config.quality = 7; // Medium-high quality
    return config;
}

void RenderingUtils::drawWuLine(TFT_eSprite& sprite, float x1, float y1, float x2, float y2,
                               uint16_t color, float gamma) {
    const bool steep = fabs(y2 - y1) > fabs(x2 - x1);
    if (steep) {
        std::swap(x1, y1);
        std::swap(x2, y2);
    }
    if (x1 > x2) {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }

    const float dx = x2 - x1;
    const float dy = y2 - y1;
    const float gradient = (dx == 0.0f) ? 1.0f : dy / dx;

    // Handle first endpoint
    int xend = round(x1);
    float yend = y1 + gradient * (xend - x1);
    float xgap = 1 - fract(x1 + 0.5);
    int xpxl1 = xend;
    int ypxl1 = floor(yend);

    plotAAPixel(sprite, xpxl1, ypxl1, color, fract(yend) * xgap);
    plotAAPixel(sprite, xpxl1, ypxl1 + 1, color, (1 - fract(yend)) * xgap);
    float intery = yend + gradient;

    // Handle second endpoint
    xend = round(x2);
    yend = y2 + gradient * (xend - x2);
    xgap = fract(x2 + 0.5);
    int xpxl2 = xend;
    int ypxl2 = floor(yend);

    plotAAPixel(sprite, xpxl2, ypxl2, color, fract(yend) * xgap);
    plotAAPixel(sprite, xpxl2, ypxl2 + 1, color, (1 - fract(yend)) * xgap);

    // Main loop
    if (steep) {
        for (int x = xpxl1 + 1; x < xpxl2; x++) {
            plotAAPixel(sprite, floor(intery), x, color, fract(intery));
            plotAAPixel(sprite, floor(intery) + 1, x, color, 1 - fract(intery));
            intery += gradient;
        }
    } else {
        for (int x = xpxl1 + 1; x < xpxl2; x++) {
            plotAAPixel(sprite, x, floor(intery), color, fract(intery));
            plotAAPixel(sprite, x, floor(intery) + 1, color, 1 - fract(intery));
            intery += gradient;
        }
    }
}

void RenderingUtils::plotAAPixel(TFT_eSprite& sprite, int x, int y, uint16_t color, float alpha) {
    if (alpha <= 0.0f) return;
    if (alpha >= 1.0f) {
        sprite.drawPixel(x, y, color);
        return;
    }

    // Get background color and blend
    uint16_t bgColor = sprite.readPixel(x, y);
    uint16_t blendedColor = blendColors(bgColor, color, alpha, BLEND_NORMAL);
    sprite.drawPixel(x, y, blendedColor);
}

void RenderingUtils::drawCircleMidpoint(TFT_eSprite& sprite, int centerX, int centerY,
                                        int radius, uint16_t color, bool filled) {
    int x = radius;
    int y = 0;
    int err = 0;

    while (x >= y) {
        if (filled) {
            // Draw filled circle
            sprite.drawFastHLine(centerX - x, centerY + y, 2 * x, color);
            sprite.drawFastHLine(centerX - x, centerY - y, 2 * x, color);
            sprite.drawFastHLine(centerX - y, centerY + x, 2 * y, color);
            sprite.drawFastHLine(centerX - y, centerY - x, 2 * y, color);
        } else {
            // Draw circle outline
            sprite.drawPixel(centerX + x, centerY + y, color);
            sprite.drawPixel(centerX + y, centerY + x, color);
            sprite.drawPixel(centerX - y, centerY + x, color);
            sprite.drawPixel(centerX - x, centerY + y, color);
            sprite.drawPixel(centerX - x, centerY - y, color);
            sprite.drawPixel(centerX - y, centerY - x, color);
            sprite.drawPixel(centerX + y, centerY - x, color);
            sprite.drawPixel(centerX + x, centerY - y, color);
        }

        if (err <= 0) {
            y += 1;
            err += 2 * y + 1;
        }
        if (err > 0) {
            x -= 1;
            err -= 2 * x + 1;
        }
    }
}

float RenderingUtils::getDistance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}