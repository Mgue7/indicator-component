#pragma once

#include <string_view>

#include <raylib.h>
#include <string>

#include <pl/graphics/component.hpp>
#include <pl/graphics/gpu_texture.hpp>

namespace PL::Graphics::Components {
  class Indicator: public Component {
  protected:
    bool blink;
    float radius;
    float time = 0;
    Color color;
    bool enable;
    GPUTexture on_texture;
    GPUTexture off_texture;


    inline void update() override {
      if (!enable)
        DrawTextureEx(off_texture.get_handle(), position, rotation, 1, WHITE);
      else {
        if (time < 1 && blink)
          DrawTextureEx(off_texture.get_handle(), position, rotation, 1, WHITE);
        else
          DrawTextureEx(on_texture.get_handle(), position, rotation, 1, WHITE);
        if (time < 2)
          time += 0.01;
        else
          time = 0;
      }
    }

  public:
    inline Indicator(Vector2 _position, bool _blink, float _radius, Color _color, GPUTexture && _on_texture, GPUTexture && _off_texture):
     Component(_position, 0),
     blink(_blink), radius(_radius), color(_color), on_texture(std::move(_on_texture)), off_texture(std::move(_off_texture)) {
    }
    void start_blinking() {
      blink = true;
    }

    void stop_blinking() {
      blink = false;
    }
    void set_enable() {
      enable = true;
    }
    void clear_enable() {
      enable = false;
    }
  };
}
