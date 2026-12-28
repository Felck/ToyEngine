module;

#define IMPL_EVENT_TYPE(type)                                  \
  static EventType getStaticType() { return EventType::type; } \
  virtual EventType getEventType() const override { return getStaticType(); }

#define IMPL_EVENT_CATEGORY(category) \
  virtual int getCategories() const override { return category; }

export module TE:Events;

import std;

export namespace TE {
// clang-format off
enum class EventType {
  None = 0,
  WindowClose, WindowResize, FramebufferResize, WindowFocus, WindowLostFocus,
  KeyPressed, KeyReleased,
  MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
};

enum EventCategory {
  None                = 0,
  WindowCategory      = 1 << 0,
  InputCategory       = 1 << 1,
  KeyboardCategory    = 1 << 2,
  MouseCategory       = 1 << 3,
  MouseButtonCategory = 1 << 4
};
// clang-format on

class Event {
 public:
  bool handled = false;

  virtual EventType getEventType() const = 0;
  virtual int getCategories() const = 0;

  inline bool isInCategory(EventCategory category) { return getCategories() & category; }

  template <typename T, typename F>
  bool dispatch(const F& func) {
    if (this->getEventType() == T::getStaticType()) {
      this->handled |= func(static_cast<T&>(*this));
      return true;
    }
    return false;
  }
};

// ---------------------------------------------------------------------------
// Key events
// ---------------------------------------------------------------------------

class KeyEvent : public Event {
 public:
  IMPL_EVENT_CATEGORY(InputCategory | KeyboardCategory)

  inline int getKeyCode() const { return keyCode; }

 protected:
  explicit KeyEvent(int keyCode) : keyCode(keyCode) {}
  int keyCode;
};

class KeyPressedEvent : public KeyEvent {
 public:
  IMPL_EVENT_TYPE(KeyPressed)

  KeyPressedEvent(int keyCode, int repeatCount) : KeyEvent(keyCode), repeatCount(repeatCount) {}

  inline int getRepeatCount() const { return repeatCount; }

 private:
  int repeatCount;
};

class KeyReleasedEvent : public KeyEvent {
 public:
  IMPL_EVENT_TYPE(KeyReleased)

  KeyReleasedEvent(int keyCode) : KeyEvent(keyCode) {}
};

// ---------------------------------------------------------------------------
// Mouse events
// ---------------------------------------------------------------------------

class MouseMovedEvent : public Event {
 public:
  IMPL_EVENT_CATEGORY(InputCategory | MouseCategory)
  IMPL_EVENT_TYPE(MouseMoved)

  MouseMovedEvent(float x, float y) : x(x), y(y) {}

  inline float getX() const { return x; }
  inline float getY() const { return y; }

 private:
  float x, y;
};

class MouseScrolledEvent : public Event {
 public:
  IMPL_EVENT_CATEGORY(InputCategory | MouseCategory)
  IMPL_EVENT_TYPE(MouseScrolled)

  MouseScrolledEvent(float xOffset, float yOffset) : xOffset(xOffset), yOffset(yOffset) {}

  inline float getXOffset() const { return xOffset; }
  inline float getYOffset() const { return yOffset; }

 private:
  float xOffset, yOffset;
};

class MouseButtonEvent : public Event {
 public:
  IMPL_EVENT_CATEGORY(InputCategory | MouseCategory)

  inline int getButton() const { return button; }

 protected:
  MouseButtonEvent(int button) : button(button) {}

  int button;
};

class MouseButtonPressedEvent : public MouseButtonEvent {
 public:
  IMPL_EVENT_TYPE(MouseButtonPressed)

  MouseButtonPressedEvent(int button) : MouseButtonEvent(button) {}
};

class MouseButtonReleasedEvent : public MouseButtonEvent {
 public:
  IMPL_EVENT_TYPE(MouseButtonReleased)

  MouseButtonReleasedEvent(int button) : MouseButtonEvent(button) {}
};

// ---------------------------------------------------------------------------
// Window events
// ---------------------------------------------------------------------------

class WindowResizeEvent : public Event {
 public:
  IMPL_EVENT_CATEGORY(WindowCategory)
  IMPL_EVENT_TYPE(WindowResize)

  WindowResizeEvent(std::uint32_t width, std::uint32_t height) : width(width), height(height) {}

  std::uint32_t getWidth() const { return width; }
  std::uint32_t getHeight() const { return height; }

 private:
  std::uint32_t width, height;
};

class FramebufferResizeEvent : public Event {
 public:
  IMPL_EVENT_CATEGORY(WindowCategory)
  IMPL_EVENT_TYPE(FramebufferResize)

  FramebufferResizeEvent(std::uint32_t width, std::uint32_t height)
      : width(width), height(height) {}

  std::uint32_t getWidth() const { return width; }
  std::uint32_t getHeight() const { return height; }

 private:
  std::uint32_t width, height;
};

class WindowCloseEvent : public Event {
 public:
  IMPL_EVENT_CATEGORY(WindowCategory)
  IMPL_EVENT_TYPE(WindowClose)
};

}  // namespace TE