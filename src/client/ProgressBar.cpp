#include "ProgressBar.h"
#include "lib/sdl2w/Window.h"

namespace program {
namespace ui {
void ProgressBar::setProps(sdl2w::Window&, const ProgressProps& props) {
  this->props = props;
}

void ProgressBar::draw(sdl2w::Window& window) {
  auto& draw = window.getDraw();
  const int borderSize = 2;

  draw.drawRect(
      props.layout.x, props.layout.y, props.layout.width, props.layout.height, props.bgColor);
  draw.drawRect(
      props.layout.x + borderSize,
      props.layout.y + borderSize,
      static_cast<int>(static_cast<double>(props.layout.width - borderSize * 2) * pct),
      props.layout.height - borderSize * 2,
      props.fgColor);
}
} // namespace ui
} // namespace program
