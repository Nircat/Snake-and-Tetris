#ifndef S21_DESKTOP_VIEW_H_
#define S21_DESKTOP_VIEW_H_

#include <functional>

#include "game_types.h"

namespace s21::snake {

class DesktopView {
 public:
  using ActionHandler = std::function<void(UserAction)>;

  virtual ~DesktopView() = default;

  virtual void SetActionHandler(ActionHandler handler) = 0;
  virtual void Draw(const GameInfo_t& info) = 0;
  virtual void Run() = 0;
};

}  // namespace s21::snake

#endif  // S21_DESKTOP_VIEW_H_