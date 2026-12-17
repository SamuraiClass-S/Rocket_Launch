#pragma once

#include <cstddef>
#include <functional>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

#include <krpc/decoder.hpp>
#include <krpc/encoder.hpp>
#include <krpc/error.hpp>
#include <krpc/event.hpp>
#include <krpc/hash.hpp>
#include <krpc/remote_object.hpp>
#include <krpc/remote_service.hpp>
#include <krpc/stream.hpp>

#include <krpc/services/std_lib.hpp>

// Generated code uses the deprecated declarations it makes, such as a stream of a deprecated
// structure. A use in a program still warns.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#elif defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4996)
#endif

namespace krpc {
namespace services {

class UI : public ::krpc::RemoteService {
 public:
  explicit UI(const ::krpc::Connection& connection);

  // Class forward declarations
  class Button;
  class Canvas;
  class Dropdown;
  class Image;
  class InputField;
  class Layout;
  class LayoutElement;
  class Panel;
  class RectTransform;
  class ScrollView;
  class SizeFitter;
  class Slider;
  class Text;
  class Toggle;
  class ToggleGroup;

  // Structure forward declarations
  struct Padding;

  /**
   * How a size fitter sizes a panel along one direction.
   */
  enum struct ContentSizeFit {
    /**
     * Leave the size alone.
     */
    unconstrained = 0,
    /**
     * Use the smallest size the contents will fit in.
     */
    min_size = 1,
    /**
     * Use the size the contents ask for.
     */
    preferred_size = 2
  };

  /**
   * Font style.
   */
  enum struct FontStyle {
    /**
     * Normal.
     */
    normal = 0,
    /**
     * Bold.
     */
    bold = 1,
    /**
     * Italic.
     */
    italic = 2,
    /**
     * Bold and italic.
     */
    bold_and_italic = 3
  };

  /**
   * What fixes the shape of a grid layout.
   */
  enum struct GridConstraint {
    /**
     * Fit as many columns and rows as the size of the panel allows.
     */
    flexible = 0,
    /**
     * Use a fixed number of columns, and as many rows as are needed.
     */
    fixed_column_count = 1,
    /**
     * Use a fixed number of rows, and as many columns as are needed.
     */
    fixed_row_count = 2
  };

  /**
   * What an input field lets the user type into it.
   */
  enum struct InputContentType {
    /**
     * Any text.
     */
    standard = 0,
    /**
     * A whole number: digits, with a leading minus sign.
     */
    integer = 1,
    /**
     * A number: digits, with a decimal separator and a leading minus sign.
     */
    decimal = 2,
    /**
     * Letters and digits.
     */
    alphanumeric = 3,
    /**
     * Any text, drawn as asterisks so that it cannot be read off the screen.
     */
    password = 4
  };

  /**
   * Message position.
   */
  enum struct MessagePosition {
    /**
     * Bottom center.
     */
    bottom_center = 0,
    /**
     * Top center.
     */
    top_center = 1,
    /**
     * Top left.
     */
    top_left = 2,
    /**
     * Top right.
     */
    top_right = 3
  };

  /**
   * How the background of a panel is drawn.
   */
  enum struct PanelStyle {
    /**
     * As a window, the heavier of the two frames the game uses.
     */
    window = 0,
    /**
     * As a box, the lighter frame the game groups related controls in.
     */
    box = 1,
    /**
     * Not drawn at all, leaving whatever is behind the panel showing through.
     */
    none = 2
  };

  /**
   * Text alignment.
   */
  enum struct TextAlignment {
    /**
     * Left aligned.
     */
    left = 0,
    /**
     * Right aligned.
     */
    right = 1,
    /**
     * Center aligned.
     */
    center = 2
  };

  /**
   * Text alignment.
   */
  enum struct TextAnchor {
    /**
     * Lower center.
     */
    lower_center = 0,
    /**
     * Lower left.
     */
    lower_left = 1,
    /**
     * Lower right.
     */
    lower_right = 2,
    /**
     * Middle center.
     */
    middle_center = 3,
    /**
     * Middle left.
     */
    middle_left = 4,
    /**
     * Middle right.
     */
    middle_right = 5,
    /**
     * Upper center.
     */
    upper_center = 6,
    /**
     * Upper left.
     */
    upper_left = 7,
    /**
     * Upper right.
     */
    upper_right = 8
  };

  /**
   * Add a new canvas.
   *
   * If you want to add UI elements to KSPs stock UI canvas, use krpc::services::UI::stock_canvas().
   */
  UI::Canvas add_canvas();

  /**
   * Remove all user interface elements.
   * @param client_only If true, only remove objects created by the calling client.
   */
  void clear(bool client_only);

  /**
   * Display a message on the screen.
   *
   * The message appears just like a stock message, for example quicksave or quickload messages.
   * @param content Message content.
   * @param duration Duration before the message disappears, in seconds.
   * @param position Position to display the message.
   * @param size Size of the message, differs per position.
   * @param color The color of the message.
   */
  void message(std::string content, float duration, UI::MessagePosition position, StdLib::ColorRGBA color, float size);

  /**
   * The stock UI canvas.
   */
  UI::Canvas stock_canvas();

  ::krpc::Stream<UI::Canvas> add_canvas_stream();

  ::krpc::Stream<void> clear_stream(bool client_only);

  ::krpc::Stream<void> message_stream(std::string content, float duration, UI::MessagePosition position, StdLib::ColorRGBA color, float size);

  ::krpc::Stream<UI::Canvas> stock_canvas_stream();

  ::krpc::schema::ProcedureCall add_canvas_call();

  ::krpc::schema::ProcedureCall clear_call(bool client_only);

  ::krpc::schema::ProcedureCall message_call(std::string content, float duration, UI::MessagePosition position, StdLib::ColorRGBA color, float size);

  ::krpc::schema::ProcedureCall stock_canvas_call();

  static ::krpc::schema::ProcedureCall add_canvas_call_template();

  static ::krpc::schema::ProcedureCall clear_call_template();

  static ::krpc::schema::ProcedureCall message_call_template();

  static ::krpc::schema::ProcedureCall stock_canvas_call_template();

  /**
   * A button that the user can click.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   */
  class Button : public ::krpc::RemoteObject<Button> {
   public:
    Button();
    Button(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * Whether the button has been clicked.
     *
     * This property is set to true when the user clicks the button.
     * A client script should reset the property to false in order to detect subsequent button presses.
     */
    bool clicked();

    /**
     * Whether the button has been clicked.
     *
     * This property is set to true when the user clicks the button.
     * A client script should reset the property to false in order to detect subsequent button presses.
     */
    void set_clicked(bool value);

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    StdLib::ColorRGBA color();

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    void set_color(StdLib::ColorRGBA value);

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    bool interactable();

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    void set_interactable(bool value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * Whether the user is holding the button down right now.
     *
     * True from the button being pressed until the pointer is released, however far
     * it has moved by then. Polling this repeats an action for as long as the
     * button is held, for nudging a value; krpc::services::UI::Button::clicked() reports each
     * completed click instead.
     */
    bool pressed();

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * The text for the button.
     */
    UI::Text text();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    std::string tooltip();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    void set_tooltip(std::string value);

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<bool> clicked_stream();

    ::krpc::Stream<StdLib::ColorRGBA> color_stream();

    ::krpc::Stream<bool> interactable_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<bool> pressed_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<UI::Text> text_stream();

    ::krpc::Stream<std::string> tooltip_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall clicked_call();

    ::krpc::schema::ProcedureCall set_clicked_call(bool value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGBA value);

    ::krpc::schema::ProcedureCall interactable_call();

    ::krpc::schema::ProcedureCall set_interactable_call(bool value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall pressed_call();

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall text_call();

    ::krpc::schema::ProcedureCall tooltip_call();

    ::krpc::schema::ProcedureCall set_tooltip_call(std::string value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall clicked_call_template();

    static ::krpc::schema::ProcedureCall set_clicked_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall interactable_call_template();

    static ::krpc::schema::ProcedureCall set_interactable_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall pressed_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall text_call_template();

    static ::krpc::schema::ProcedureCall tooltip_call_template();

    static ::krpc::schema::ProcedureCall set_tooltip_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A canvas for user interface elements. See krpc::services::UI::stock_canvas() and krpc::services::UI::add_canvas().
   */
  class Canvas : public ::krpc::RemoteObject<Canvas> {
   public:
    Canvas();
    Canvas(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Add a button to this object.
     * @param content The label for the button.
     * @param visible Whether the button is visible.
     */
    UI::Button add_button(std::string content, bool visible);

    /**
     * Add a dropdown to this object.
     * @param visible Whether the dropdown is visible.
     */
    UI::Dropdown add_dropdown(bool visible);

    /**
     * Add an image to this object.
     * @param visible Whether the image is visible.
     */
    UI::Image add_image(bool visible);

    /**
     * Add an input field to this object.
     * @param visible Whether the input field is visible.
     */
    UI::InputField add_input_field(bool visible);

    /**
     * Create a panel within this object.
     * @param visible Whether the new panel is visible.
     */
    UI::Panel add_panel(bool visible);

    /**
     * Add a scroll view to this object.
     * @param visible Whether the scroll view is visible.
     */
    UI::ScrollView add_scroll_view(bool visible);

    /**
     * Add a slider to this object.
     * @param vertical Whether the slider runs from bottom to top, rather than from left to right.
     * @param visible Whether the slider is visible.
     */
    UI::Slider add_slider(bool vertical, bool visible);

    /**
     * Add text to this object.
     * @param content The text.
     * @param visible Whether the text is visible.
     */
    UI::Text add_text(std::string content, bool visible);

    /**
     * Add a toggle to this object.
     * @param content The label for the toggle.
     * @param visible Whether the toggle is visible.
     */
    UI::Toggle add_toggle(std::string content, bool visible);

    /**
     * Add a toggle group to this object, to make a set of toggles into radio buttons.
     *
     * The group is not drawn and does not take up any space. The toggles that belong
     * to it can be added anywhere.
     */
    UI::ToggleGroup add_toggle_group();

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<UI::Button> add_button_stream(std::string content, bool visible);

    ::krpc::Stream<UI::Dropdown> add_dropdown_stream(bool visible);

    ::krpc::Stream<UI::Image> add_image_stream(bool visible);

    ::krpc::Stream<UI::InputField> add_input_field_stream(bool visible);

    ::krpc::Stream<UI::Panel> add_panel_stream(bool visible);

    ::krpc::Stream<UI::ScrollView> add_scroll_view_stream(bool visible);

    ::krpc::Stream<UI::Slider> add_slider_stream(bool vertical, bool visible);

    ::krpc::Stream<UI::Text> add_text_stream(std::string content, bool visible);

    ::krpc::Stream<UI::Toggle> add_toggle_stream(std::string content, bool visible);

    ::krpc::Stream<UI::ToggleGroup> add_toggle_group_stream();

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall add_button_call(std::string content, bool visible);

    ::krpc::schema::ProcedureCall add_dropdown_call(bool visible);

    ::krpc::schema::ProcedureCall add_image_call(bool visible);

    ::krpc::schema::ProcedureCall add_input_field_call(bool visible);

    ::krpc::schema::ProcedureCall add_panel_call(bool visible);

    ::krpc::schema::ProcedureCall add_scroll_view_call(bool visible);

    ::krpc::schema::ProcedureCall add_slider_call(bool vertical, bool visible);

    ::krpc::schema::ProcedureCall add_text_call(std::string content, bool visible);

    ::krpc::schema::ProcedureCall add_toggle_call(std::string content, bool visible);

    ::krpc::schema::ProcedureCall add_toggle_group_call();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall add_button_call_template();

    static ::krpc::schema::ProcedureCall add_dropdown_call_template();

    static ::krpc::schema::ProcedureCall add_image_call_template();

    static ::krpc::schema::ProcedureCall add_input_field_call_template();

    static ::krpc::schema::ProcedureCall add_panel_call_template();

    static ::krpc::schema::ProcedureCall add_scroll_view_call_template();

    static ::krpc::schema::ProcedureCall add_slider_call_template();

    static ::krpc::schema::ProcedureCall add_text_call_template();

    static ::krpc::schema::ProcedureCall add_toggle_call_template();

    static ::krpc::schema::ProcedureCall add_toggle_group_call_template();

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A control for choosing one of a list of options, which are shown when it is clicked.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   */
  class Dropdown : public ::krpc::RemoteObject<Dropdown> {
   public:
    Dropdown();
    Dropdown(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * Whether the chosen option has been changed.
     *
     * This property is set to true when the user chooses an option, and not when a
     * client chooses one.
     * A client script should reset the property to false in order to detect subsequent changes.
     */
    bool changed();

    /**
     * Whether the chosen option has been changed.
     *
     * This property is set to true when the user chooses an option, and not when a
     * client chooses one.
     * A client script should reset the property to false in order to detect subsequent changes.
     */
    void set_changed(bool value);

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    StdLib::ColorRGBA color();

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    void set_color(StdLib::ColorRGBA value);

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    bool interactable();

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    void set_interactable(bool value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The options that the dropdown offers.
     *
     * Setting the options resets the selection to the first of them, or to nothing
     * when the list is empty.
     */
    std::vector<std::string> options();

    /**
     * The options that the dropdown offers.
     *
     * Setting the options resets the selection to the first of them, or to nothing
     * when the list is empty.
     */
    void set_options(std::vector<std::string> value);

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * The position in krpc::services::UI::Dropdown::options() of the option that is chosen.
     *
     * Zero while the dropdown has no options, as there is nothing to choose.
     */
    int32_t selected_index();

    /**
     * The position in krpc::services::UI::Dropdown::options() of the option that is chosen.
     *
     * Zero while the dropdown has no options, as there is nothing to choose.
     */
    void set_selected_index(int32_t value);

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    std::string tooltip();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    void set_tooltip(std::string value);

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<bool> changed_stream();

    ::krpc::Stream<StdLib::ColorRGBA> color_stream();

    ::krpc::Stream<bool> interactable_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<std::vector<std::string>> options_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<int32_t> selected_index_stream();

    ::krpc::Stream<std::string> tooltip_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall changed_call();

    ::krpc::schema::ProcedureCall set_changed_call(bool value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGBA value);

    ::krpc::schema::ProcedureCall interactable_call();

    ::krpc::schema::ProcedureCall set_interactable_call(bool value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall options_call();

    ::krpc::schema::ProcedureCall set_options_call(std::vector<std::string> value);

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall selected_index_call();

    ::krpc::schema::ProcedureCall set_selected_index_call(int32_t value);

    ::krpc::schema::ProcedureCall tooltip_call();

    ::krpc::schema::ProcedureCall set_tooltip_call(std::string value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall changed_call_template();

    static ::krpc::schema::ProcedureCall set_changed_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall interactable_call_template();

    static ::krpc::schema::ProcedureCall set_interactable_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall options_call_template();

    static ::krpc::schema::ProcedureCall set_options_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall selected_index_call_template();

    static ::krpc::schema::ProcedureCall set_selected_index_call_template();

    static ::krpc::schema::ProcedureCall tooltip_call_template();

    static ::krpc::schema::ProcedureCall set_tooltip_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A picture, or a plain colored rectangle.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   */
  class Image : public ::krpc::RemoteObject<Image> {
   public:
    Image();
    Image(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * Draw the picture from raw pixels rather than a file, so that a client can
     * draw whatever it likes, a graph for instance, and redraw it as often as it
     * likes.
     * @param data The pixels, 4 bytes per pixel: red, green, blue and alpha, each 0 to 255.
     * Pixels run left to right and rows run top to bottom, the way image files
     * store them, so the array must hold width times height times 4 bytes.
     * @param width How many pixels wide the picture is.
     * @param height How many pixels tall the picture is.
     *
     * Redrawing at an unchanged size draws into the picture already there, so a
     * picture redrawn every update does not build a new one each time.
     */
    void set_pixels(std::string data, int32_t width, int32_t height);

    /**
     * Redraw part of a picture drawn with krpc::services::UI::Image::set_pixels(): a block of the
     * given size, with its top left corner x pixels in from the left edge and y
     * pixels down from the top. The rest of the picture is left as it is, so a
     * change to a small part of a large picture, one new column of a scrolling
     * graph for instance, only sends the part that changed.
     * @param data The pixels of the block, laid out as for krpc::services::UI::Image::set_pixels(): 4 bytes
     * per pixel, rows top to bottom, width times height times 4 bytes in all.
     * @param x How many pixels the block sits in from the left edge.
     * @param y How many pixels the block sits down from the top.
     * @param width How many pixels wide the block is.
     * @param height How many pixels tall the block is.
     *
     * The image must already be showing a picture drawn from raw pixels, which is
     * what sets the size, and the block must fit inside it. A picture loaded from
     * a file cannot be redrawn this way: the file contents a client reads back
     * would no longer be what is on the screen.
     */
    void update_pixels(std::string data, int32_t x, int32_t y, int32_t width, int32_t height);

    /**
     * The color the image is tinted with, or the color of the rectangle when no
     * picture is set.
     */
    StdLib::ColorRGBA color();

    /**
     * The color the image is tinted with, or the color of the rectangle when no
     * picture is set.
     */
    void set_color(StdLib::ColorRGBA value);

    /**
     * The picture to show, as the contents of a PNG or JPEG file. Set it to an empty
     * array to show a plain rectangle instead.
     *
     * Reading this returns what was last set, not what is on the screen, and returns
     * an empty array if no picture has been set. A picture drawn with
     * krpc::services::UI::Image::set_pixels() is not returned here either.
     */
    std::string content();

    /**
     * The picture to show, as the contents of a PNG or JPEG file. Set it to an empty
     * array to show a plain rectangle instead.
     *
     * Reading this returns what was last set, not what is on the screen, and returns
     * an empty array if no picture has been set. A picture drawn with
     * krpc::services::UI::Image::set_pixels() is not returned here either.
     */
    void set_content(std::string value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<void> set_pixels_stream(std::string data, int32_t width, int32_t height);

    ::krpc::Stream<void> update_pixels_stream(std::string data, int32_t x, int32_t y, int32_t width, int32_t height);

    ::krpc::Stream<StdLib::ColorRGBA> color_stream();

    ::krpc::Stream<std::string> content_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall set_pixels_call(std::string data, int32_t width, int32_t height);

    ::krpc::schema::ProcedureCall update_pixels_call(std::string data, int32_t x, int32_t y, int32_t width, int32_t height);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGBA value);

    ::krpc::schema::ProcedureCall content_call();

    ::krpc::schema::ProcedureCall set_content_call(std::string value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall set_pixels_call_template();

    static ::krpc::schema::ProcedureCall update_pixels_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall content_call_template();

    static ::krpc::schema::ProcedureCall set_content_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * An input field.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   */
  class InputField : public ::krpc::RemoteObject<InputField> {
   public:
    InputField();
    InputField(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * Whether the input field has been changed.
     *
     * This property is set to true when the user modifies the value of the input field,
     * and not when a client sets it.
     * A client script should reset the property to false in order to detect subsequent changes.
     */
    bool changed();

    /**
     * Whether the input field has been changed.
     *
     * This property is set to true when the user modifies the value of the input field,
     * and not when a client sets it.
     * A client script should reset the property to false in order to detect subsequent changes.
     */
    void set_changed(bool value);

    /**
     * The most characters the user can type into the field, or 0 for no limit.
     */
    int32_t character_limit();

    /**
     * The most characters the user can type into the field, or 0 for no limit.
     */
    void set_character_limit(int32_t value);

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    StdLib::ColorRGBA color();

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    void set_color(StdLib::ColorRGBA value);

    /**
     * The content the field accepts from the user. Keystrokes that do not fit are
     * ignored as they are typed, so a numeric field only ever shows a number.
     *
     * The filter applies to typing alone. A value set by a client is shown as it is
     * given.
     */
    UI::InputContentType content_type();

    /**
     * The content the field accepts from the user. Keystrokes that do not fit are
     * ignored as they are typed, so a numeric field only ever shows a number.
     *
     * The filter applies to typing alone. A value set by a client is shown as it is
     * given.
     */
    void set_content_type(UI::InputContentType value);

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    bool interactable();

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    void set_interactable(bool value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The placeholder text component of the input field.
     *
     * Set its krpc::services::UI::Text::content() to the hint to show while the field is empty.
     * The hint is hidden as soon as the field has a value.
     */
    UI::Text placeholder();

    /**
     * Whether the user is stopped from editing the field. The value can still be
     * selected and copied, and a client can still set it.
     *
     * A read-only field is drawn as normal. Make the field not interactable instead
     * to gray it out and stop the user selecting it.
     */
    bool read_only();

    /**
     * Whether the user is stopped from editing the field. The value can still be
     * selected and copied, and a client can still set it.
     *
     * A read-only field is drawn as normal. Make the field not interactable instead
     * to gray it out and stop the user selecting it.
     */
    void set_read_only(bool value);

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * The text component of the input field.
     *
     * Use krpc::services::UI::InputField::value() to get and set the value in the field.
     * This object can be used to alter the style of the input field's text.
     */
    UI::Text text();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    std::string tooltip();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    void set_tooltip(std::string value);

    /**
     * The value of the input field.
     */
    std::string value();

    /**
     * The value of the input field.
     */
    void set_value(std::string value);

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<bool> changed_stream();

    ::krpc::Stream<int32_t> character_limit_stream();

    ::krpc::Stream<StdLib::ColorRGBA> color_stream();

    ::krpc::Stream<UI::InputContentType> content_type_stream();

    ::krpc::Stream<bool> interactable_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<UI::Text> placeholder_stream();

    ::krpc::Stream<bool> read_only_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<UI::Text> text_stream();

    ::krpc::Stream<std::string> tooltip_stream();

    ::krpc::Stream<std::string> value_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall changed_call();

    ::krpc::schema::ProcedureCall set_changed_call(bool value);

    ::krpc::schema::ProcedureCall character_limit_call();

    ::krpc::schema::ProcedureCall set_character_limit_call(int32_t value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGBA value);

    ::krpc::schema::ProcedureCall content_type_call();

    ::krpc::schema::ProcedureCall set_content_type_call(UI::InputContentType value);

    ::krpc::schema::ProcedureCall interactable_call();

    ::krpc::schema::ProcedureCall set_interactable_call(bool value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall placeholder_call();

    ::krpc::schema::ProcedureCall read_only_call();

    ::krpc::schema::ProcedureCall set_read_only_call(bool value);

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall text_call();

    ::krpc::schema::ProcedureCall tooltip_call();

    ::krpc::schema::ProcedureCall set_tooltip_call(std::string value);

    ::krpc::schema::ProcedureCall value_call();

    ::krpc::schema::ProcedureCall set_value_call(std::string value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall changed_call_template();

    static ::krpc::schema::ProcedureCall set_changed_call_template();

    static ::krpc::schema::ProcedureCall character_limit_call_template();

    static ::krpc::schema::ProcedureCall set_character_limit_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall content_type_call_template();

    static ::krpc::schema::ProcedureCall set_content_type_call_template();

    static ::krpc::schema::ProcedureCall interactable_call_template();

    static ::krpc::schema::ProcedureCall set_interactable_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall placeholder_call_template();

    static ::krpc::schema::ProcedureCall read_only_call_template();

    static ::krpc::schema::ProcedureCall set_read_only_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall text_call_template();

    static ::krpc::schema::ProcedureCall tooltip_call_template();

    static ::krpc::schema::ProcedureCall set_tooltip_call_template();

    static ::krpc::schema::ProcedureCall value_call_template();

    static ::krpc::schema::ProcedureCall set_value_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * Arranges the elements of a panel automatically, so that they do not have to be
   * positioned one by one. See krpc::services::UI::Panel::add_horizontal_layout(),
   * krpc::services::UI::Panel::add_vertical_layout() and krpc::services::UI::Panel::add_grid_layout().
   */
  class Layout : public ::krpc::RemoteObject<Layout> {
   public:
    Layout();
    Layout(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The size of each cell of a grid layout, in pixels.
     *
     * Only applies to a grid layout. Throws an exception for the other layouts, whose
     * elements are sized individually using their layout elements.
     */
    std::tuple<double, double> cell_size();

    /**
     * The size of each cell of a grid layout, in pixels.
     *
     * Only applies to a grid layout. Throws an exception for the other layouts, whose
     * elements are sized individually using their layout elements.
     */
    void set_cell_size(std::tuple<double, double> value);

    /**
     * Where the elements are placed within the space the layout has to fill.
     */
    UI::TextAnchor child_alignment();

    /**
     * Where the elements are placed within the space the layout has to fill.
     */
    void set_child_alignment(UI::TextAnchor value);

    /**
     * What fixes the shape of a grid layout.
     *
     * Only applies to a grid layout. Throws an exception for the other layouts.
     */
    UI::GridConstraint constraint();

    /**
     * What fixes the shape of a grid layout.
     *
     * Only applies to a grid layout. Throws an exception for the other layouts.
     */
    void set_constraint(UI::GridConstraint value);

    /**
     * The number of columns or rows that krpc::services::UI::Layout::constraint() fixes, ignored when
     * the constraint is krpc::services::UI::GridConstraint::flexible.
     *
     * Only applies to a grid layout. Throws an exception for the other layouts.
     */
    int32_t constraint_count();

    /**
     * The number of columns or rows that krpc::services::UI::Layout::constraint() fixes, ignored when
     * the constraint is krpc::services::UI::GridConstraint::flexible.
     *
     * Only applies to a grid layout. Throws an exception for the other layouts.
     */
    void set_constraint_count(int32_t value);

    /**
     * The gap left inside the edges of the panel.
     */
    UI::Padding padding();

    /**
     * The gap left inside the edges of the panel.
     */
    void set_padding(UI::Padding value);

    /**
     * The gap left between the elements, in pixels. A grid layout uses it in both
     * directions.
     */
    float spacing();

    /**
     * The gap left between the elements, in pixels. A grid layout uses it in both
     * directions.
     */
    void set_spacing(float value);

    ::krpc::Stream<std::tuple<double, double>> cell_size_stream();

    ::krpc::Stream<UI::TextAnchor> child_alignment_stream();

    ::krpc::Stream<UI::GridConstraint> constraint_stream();

    ::krpc::Stream<int32_t> constraint_count_stream();

    ::krpc::Stream<UI::Padding> padding_stream();

    ::krpc::Stream<float> spacing_stream();

    ::krpc::schema::ProcedureCall cell_size_call();

    ::krpc::schema::ProcedureCall set_cell_size_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall child_alignment_call();

    ::krpc::schema::ProcedureCall set_child_alignment_call(UI::TextAnchor value);

    ::krpc::schema::ProcedureCall constraint_call();

    ::krpc::schema::ProcedureCall set_constraint_call(UI::GridConstraint value);

    ::krpc::schema::ProcedureCall constraint_count_call();

    ::krpc::schema::ProcedureCall set_constraint_count_call(int32_t value);

    ::krpc::schema::ProcedureCall padding_call();

    ::krpc::schema::ProcedureCall set_padding_call(UI::Padding value);

    ::krpc::schema::ProcedureCall spacing_call();

    ::krpc::schema::ProcedureCall set_spacing_call(float value);

    static ::krpc::schema::ProcedureCall cell_size_call_template();

    static ::krpc::schema::ProcedureCall set_cell_size_call_template();

    static ::krpc::schema::ProcedureCall child_alignment_call_template();

    static ::krpc::schema::ProcedureCall set_child_alignment_call_template();

    static ::krpc::schema::ProcedureCall constraint_call_template();

    static ::krpc::schema::ProcedureCall set_constraint_call_template();

    static ::krpc::schema::ProcedureCall constraint_count_call_template();

    static ::krpc::schema::ProcedureCall set_constraint_count_call_template();

    static ::krpc::schema::ProcedureCall padding_call_template();

    static ::krpc::schema::ProcedureCall set_padding_call_template();

    static ::krpc::schema::ProcedureCall spacing_call_template();

    static ::krpc::schema::ProcedureCall set_spacing_call_template();
  };

  /**
   * How much space a user interface element asks a krpc::services::UI::Layout for.
   *
   * A layout gives every element its minimum size first. Any space left over is shared
   * out to bring elements up to their preferred size, and anything still left over is
   * shared between the elements with a flexible size, in proportion to it.
   */
  class LayoutElement : public ::krpc::RemoteObject<LayoutElement> {
   public:
    LayoutElement();
    LayoutElement(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The share the element takes of the space left over once every element has its
     * preferred size. A negative value in either direction takes no share.
     */
    std::tuple<double, double> flexible_size();

    /**
     * The share the element takes of the space left over once every element has its
     * preferred size. A negative value in either direction takes no share.
     */
    void set_flexible_size(std::tuple<double, double> value);

    /**
     * Whether the layout leaves the element out and lets it be positioned by hand.
     */
    bool ignore_layout();

    /**
     * Whether the layout leaves the element out and lets it be positioned by hand.
     */
    void set_ignore_layout(bool value);

    /**
     * The smallest size the element can be given, in pixels. A negative value in either
     * direction leaves that direction unconstrained.
     */
    std::tuple<double, double> min_size();

    /**
     * The smallest size the element can be given, in pixels. A negative value in either
     * direction leaves that direction unconstrained.
     */
    void set_min_size(std::tuple<double, double> value);

    /**
     * The size the element asks for, in pixels. A negative value in either direction
     * leaves that direction unconstrained.
     */
    std::tuple<double, double> preferred_size();

    /**
     * The size the element asks for, in pixels. A negative value in either direction
     * leaves that direction unconstrained.
     */
    void set_preferred_size(std::tuple<double, double> value);

    ::krpc::Stream<std::tuple<double, double>> flexible_size_stream();

    ::krpc::Stream<bool> ignore_layout_stream();

    ::krpc::Stream<std::tuple<double, double>> min_size_stream();

    ::krpc::Stream<std::tuple<double, double>> preferred_size_stream();

    ::krpc::schema::ProcedureCall flexible_size_call();

    ::krpc::schema::ProcedureCall set_flexible_size_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall ignore_layout_call();

    ::krpc::schema::ProcedureCall set_ignore_layout_call(bool value);

    ::krpc::schema::ProcedureCall min_size_call();

    ::krpc::schema::ProcedureCall set_min_size_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall preferred_size_call();

    ::krpc::schema::ProcedureCall set_preferred_size_call(std::tuple<double, double> value);

    static ::krpc::schema::ProcedureCall flexible_size_call_template();

    static ::krpc::schema::ProcedureCall set_flexible_size_call_template();

    static ::krpc::schema::ProcedureCall ignore_layout_call_template();

    static ::krpc::schema::ProcedureCall set_ignore_layout_call_template();

    static ::krpc::schema::ProcedureCall min_size_call_template();

    static ::krpc::schema::ProcedureCall set_min_size_call_template();

    static ::krpc::schema::ProcedureCall preferred_size_call_template();

    static ::krpc::schema::ProcedureCall set_preferred_size_call_template();
  };

  /**
   * A container for user interface elements.
   * Added to a krpc::services::UI::Canvas or another panel.
   */
  class Panel : public ::krpc::RemoteObject<Panel> {
   public:
    Panel();
    Panel(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Add a button to this object.
     * @param content The label for the button.
     * @param visible Whether the button is visible.
     */
    UI::Button add_button(std::string content, bool visible);

    /**
     * Add a dropdown to this object.
     * @param visible Whether the dropdown is visible.
     */
    UI::Dropdown add_dropdown(bool visible);

    /**
     * Arrange the elements of the panel in a grid of equally sized cells.
     *
     * The number of columns follows from the size of the panel and the size of a cell.
     * Use krpc::services::UI::Layout::constraint() to fix it instead.
     */
    UI::Layout add_grid_layout();

    /**
     * Arrange the elements of the panel in a row.
     */
    UI::Layout add_horizontal_layout();

    /**
     * Add an image to this object.
     * @param visible Whether the image is visible.
     */
    UI::Image add_image(bool visible);

    /**
     * Add an input field to this object.
     * @param visible Whether the input field is visible.
     */
    UI::InputField add_input_field(bool visible);

    /**
     * Create a panel within this object.
     * @param visible Whether the new panel is visible.
     */
    UI::Panel add_panel(bool visible);

    /**
     * Add a scroll view to this object.
     * @param visible Whether the scroll view is visible.
     */
    UI::ScrollView add_scroll_view(bool visible);

    /**
     * Add a slider to this object.
     * @param vertical Whether the slider runs from bottom to top, rather than from left to right.
     * @param visible Whether the slider is visible.
     */
    UI::Slider add_slider(bool vertical, bool visible);

    /**
     * Add text to this object.
     * @param content The text.
     * @param visible Whether the text is visible.
     */
    UI::Text add_text(std::string content, bool visible);

    /**
     * Add a toggle to this object.
     * @param content The label for the toggle.
     * @param visible Whether the toggle is visible.
     */
    UI::Toggle add_toggle(std::string content, bool visible);

    /**
     * Add a toggle group to this object, to make a set of toggles into radio buttons.
     *
     * The group is not drawn and does not take up any space. The toggles that belong
     * to it can be added anywhere.
     */
    UI::ToggleGroup add_toggle_group();

    /**
     * Arrange the elements of the panel in a column.
     */
    UI::Layout add_vertical_layout();

    /**
     * Draw the panel in front of the other elements beside it. Elements are drawn
     * in the order they were added, so of two overlapping panels the newer hides
     * part of the older until the older is brought to the front.
     *
     * A draggable panel also brings itself to the front when the user starts
     * dragging it, the way a window comes to the front when it is clicked.
     */
    void bring_to_front();

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * The color the background of the panel is tinted with.
     *
     * Has no effect while the style of the panel is krpc::services::UI::PanelStyle::none,
     * as the panel is then not drawn at all.
     */
    StdLib::ColorRGBA color();

    /**
     * The color the background of the panel is tinted with.
     *
     * Has no effect while the style of the panel is krpc::services::UI::PanelStyle::none,
     * as the panel is then not drawn at all.
     */
    void set_color(StdLib::ColorRGBA value);

    /**
     * Whether the user can move the panel by dragging it.
     *
     * Dragging anywhere on the panel moves it, including over the elements it
     * contains, unless one of them takes the pointer for itself. Give a panel a title
     * bar of its own if only part of it should move it.
     * A panel whose style is krpc::services::UI::PanelStyle::none is not drawn, so it takes
     * no pointer events of its own and can only be dragged by the elements it
     * contains.
     */
    bool draggable();

    /**
     * Whether the user can move the panel by dragging it.
     *
     * Dragging anywhere on the panel moves it, including over the elements it
     * contains, unless one of them takes the pointer for itself. Give a panel a title
     * bar of its own if only part of it should move it.
     * A panel whose style is krpc::services::UI::PanelStyle::none is not drawn, so it takes
     * no pointer events of its own and can only be dragged by the elements it
     * contains.
     */
    void set_draggable(bool value);

    /**
     * The layout that arranges the elements of the panel, or `null` if they are
     * positioned by hand.
     */
    std::optional<UI::Layout> layout();

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * Sizes the panel to fit what it contains.
     *
     * Both directions start out unconstrained, which leaves the size of the panel
     * alone.
     */
    UI::SizeFitter size_fitter();

    /**
     * How the background of the panel is drawn. A box is the frame to group related
     * controls in, and is how a group box is made.
     */
    UI::PanelStyle style();

    /**
     * How the background of the panel is drawn. A box is the frame to group related
     * controls in, and is how a group box is made.
     */
    void set_style(UI::PanelStyle value);

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<UI::Button> add_button_stream(std::string content, bool visible);

    ::krpc::Stream<UI::Dropdown> add_dropdown_stream(bool visible);

    ::krpc::Stream<UI::Layout> add_grid_layout_stream();

    ::krpc::Stream<UI::Layout> add_horizontal_layout_stream();

    ::krpc::Stream<UI::Image> add_image_stream(bool visible);

    ::krpc::Stream<UI::InputField> add_input_field_stream(bool visible);

    ::krpc::Stream<UI::Panel> add_panel_stream(bool visible);

    ::krpc::Stream<UI::ScrollView> add_scroll_view_stream(bool visible);

    ::krpc::Stream<UI::Slider> add_slider_stream(bool vertical, bool visible);

    ::krpc::Stream<UI::Text> add_text_stream(std::string content, bool visible);

    ::krpc::Stream<UI::Toggle> add_toggle_stream(std::string content, bool visible);

    ::krpc::Stream<UI::ToggleGroup> add_toggle_group_stream();

    ::krpc::Stream<UI::Layout> add_vertical_layout_stream();

    ::krpc::Stream<void> bring_to_front_stream();

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<StdLib::ColorRGBA> color_stream();

    ::krpc::Stream<bool> draggable_stream();

    ::krpc::Stream<std::optional<UI::Layout>> layout_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<UI::SizeFitter> size_fitter_stream();

    ::krpc::Stream<UI::PanelStyle> style_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall add_button_call(std::string content, bool visible);

    ::krpc::schema::ProcedureCall add_dropdown_call(bool visible);

    ::krpc::schema::ProcedureCall add_grid_layout_call();

    ::krpc::schema::ProcedureCall add_horizontal_layout_call();

    ::krpc::schema::ProcedureCall add_image_call(bool visible);

    ::krpc::schema::ProcedureCall add_input_field_call(bool visible);

    ::krpc::schema::ProcedureCall add_panel_call(bool visible);

    ::krpc::schema::ProcedureCall add_scroll_view_call(bool visible);

    ::krpc::schema::ProcedureCall add_slider_call(bool vertical, bool visible);

    ::krpc::schema::ProcedureCall add_text_call(std::string content, bool visible);

    ::krpc::schema::ProcedureCall add_toggle_call(std::string content, bool visible);

    ::krpc::schema::ProcedureCall add_toggle_group_call();

    ::krpc::schema::ProcedureCall add_vertical_layout_call();

    ::krpc::schema::ProcedureCall bring_to_front_call();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGBA value);

    ::krpc::schema::ProcedureCall draggable_call();

    ::krpc::schema::ProcedureCall set_draggable_call(bool value);

    ::krpc::schema::ProcedureCall layout_call();

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall size_fitter_call();

    ::krpc::schema::ProcedureCall style_call();

    ::krpc::schema::ProcedureCall set_style_call(UI::PanelStyle value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall add_button_call_template();

    static ::krpc::schema::ProcedureCall add_dropdown_call_template();

    static ::krpc::schema::ProcedureCall add_grid_layout_call_template();

    static ::krpc::schema::ProcedureCall add_horizontal_layout_call_template();

    static ::krpc::schema::ProcedureCall add_image_call_template();

    static ::krpc::schema::ProcedureCall add_input_field_call_template();

    static ::krpc::schema::ProcedureCall add_panel_call_template();

    static ::krpc::schema::ProcedureCall add_scroll_view_call_template();

    static ::krpc::schema::ProcedureCall add_slider_call_template();

    static ::krpc::schema::ProcedureCall add_text_call_template();

    static ::krpc::schema::ProcedureCall add_toggle_call_template();

    static ::krpc::schema::ProcedureCall add_toggle_group_call_template();

    static ::krpc::schema::ProcedureCall add_vertical_layout_call_template();

    static ::krpc::schema::ProcedureCall bring_to_front_call_template();

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall draggable_call_template();

    static ::krpc::schema::ProcedureCall set_draggable_call_template();

    static ::krpc::schema::ProcedureCall layout_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall size_fitter_call_template();

    static ::krpc::schema::ProcedureCall style_call_template();

    static ::krpc::schema::ProcedureCall set_style_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A Unity engine Rect Transform for a UI object.
   * See the <a href="https://docs.unity3d.com/Manual/class-RectTransform.html">Unity manual</a> for more details.
   */
  class RectTransform : public ::krpc::RemoteObject<RectTransform> {
   public:
    RectTransform();
    RectTransform(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Set the minimum and maximum anchor points as a fraction of the size of the parent rectangle.
     */
    void set_anchor(std::tuple<double, double> value);

    /**
     * The anchor point for the lower left corner of the rectangle defined as a fraction of the size of the parent rectangle.
     */
    std::tuple<double, double> anchor_max();

    /**
     * The anchor point for the lower left corner of the rectangle defined as a fraction of the size of the parent rectangle.
     */
    void set_anchor_max(std::tuple<double, double> value);

    /**
     * The anchor point for the upper right corner of the rectangle defined as a fraction of the size of the parent rectangle.
     */
    std::tuple<double, double> anchor_min();

    /**
     * The anchor point for the upper right corner of the rectangle defined as a fraction of the size of the parent rectangle.
     */
    void set_anchor_min(std::tuple<double, double> value);

    /**
     * Position of the rectangles pivot point relative to the anchors.
     */
    std::tuple<double, double, double> local_position();

    /**
     * Position of the rectangles pivot point relative to the anchors.
     */
    void set_local_position(std::tuple<double, double, double> value);

    /**
     * Position of the rectangles lower left corner relative to the anchors.
     */
    std::tuple<double, double> lower_left();

    /**
     * Position of the rectangles lower left corner relative to the anchors.
     */
    void set_lower_left(std::tuple<double, double> value);

    /**
     * Location of the pivot point around which the rectangle rotates, defined as a fraction of the size of the rectangle itself.
     */
    std::tuple<double, double> pivot();

    /**
     * Location of the pivot point around which the rectangle rotates, defined as a fraction of the size of the rectangle itself.
     */
    void set_pivot(std::tuple<double, double> value);

    /**
     * Position of the rectangles pivot point relative to the anchors.
     */
    std::tuple<double, double> position();

    /**
     * Position of the rectangles pivot point relative to the anchors.
     */
    void set_position(std::tuple<double, double> value);

    /**
     * Rotation, as a quaternion, of the object around its pivot point.
     */
    std::tuple<double, double, double, double> rotation();

    /**
     * Rotation, as a quaternion, of the object around its pivot point.
     */
    void set_rotation(std::tuple<double, double, double, double> value);

    /**
     * Scale factor applied to the object in the x, y and z dimensions.
     */
    std::tuple<double, double, double> scale();

    /**
     * Scale factor applied to the object in the x, y and z dimensions.
     */
    void set_scale(std::tuple<double, double, double> value);

    /**
     * Width and height of the rectangle.
     */
    std::tuple<double, double> size();

    /**
     * Width and height of the rectangle.
     */
    void set_size(std::tuple<double, double> value);

    /**
     * Position of the rectangles upper right corner relative to the anchors.
     */
    std::tuple<double, double> upper_right();

    /**
     * Position of the rectangles upper right corner relative to the anchors.
     */
    void set_upper_right(std::tuple<double, double> value);

    ::krpc::Stream<std::tuple<double, double>> anchor_max_stream();

    ::krpc::Stream<std::tuple<double, double>> anchor_min_stream();

    ::krpc::Stream<std::tuple<double, double, double>> local_position_stream();

    ::krpc::Stream<std::tuple<double, double>> lower_left_stream();

    ::krpc::Stream<std::tuple<double, double>> pivot_stream();

    ::krpc::Stream<std::tuple<double, double>> position_stream();

    ::krpc::Stream<std::tuple<double, double, double, double>> rotation_stream();

    ::krpc::Stream<std::tuple<double, double, double>> scale_stream();

    ::krpc::Stream<std::tuple<double, double>> size_stream();

    ::krpc::Stream<std::tuple<double, double>> upper_right_stream();

    ::krpc::schema::ProcedureCall set_anchor_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall anchor_max_call();

    ::krpc::schema::ProcedureCall set_anchor_max_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall anchor_min_call();

    ::krpc::schema::ProcedureCall set_anchor_min_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall local_position_call();

    ::krpc::schema::ProcedureCall set_local_position_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall lower_left_call();

    ::krpc::schema::ProcedureCall set_lower_left_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall pivot_call();

    ::krpc::schema::ProcedureCall set_pivot_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall position_call();

    ::krpc::schema::ProcedureCall set_position_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall rotation_call();

    ::krpc::schema::ProcedureCall set_rotation_call(std::tuple<double, double, double, double> value);

    ::krpc::schema::ProcedureCall scale_call();

    ::krpc::schema::ProcedureCall set_scale_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall size_call();

    ::krpc::schema::ProcedureCall set_size_call(std::tuple<double, double> value);

    ::krpc::schema::ProcedureCall upper_right_call();

    ::krpc::schema::ProcedureCall set_upper_right_call(std::tuple<double, double> value);

    static ::krpc::schema::ProcedureCall set_anchor_call_template();

    static ::krpc::schema::ProcedureCall anchor_max_call_template();

    static ::krpc::schema::ProcedureCall set_anchor_max_call_template();

    static ::krpc::schema::ProcedureCall anchor_min_call_template();

    static ::krpc::schema::ProcedureCall set_anchor_min_call_template();

    static ::krpc::schema::ProcedureCall local_position_call_template();

    static ::krpc::schema::ProcedureCall set_local_position_call_template();

    static ::krpc::schema::ProcedureCall lower_left_call_template();

    static ::krpc::schema::ProcedureCall set_lower_left_call_template();

    static ::krpc::schema::ProcedureCall pivot_call_template();

    static ::krpc::schema::ProcedureCall set_pivot_call_template();

    static ::krpc::schema::ProcedureCall position_call_template();

    static ::krpc::schema::ProcedureCall set_position_call_template();

    static ::krpc::schema::ProcedureCall rotation_call_template();

    static ::krpc::schema::ProcedureCall set_rotation_call_template();

    static ::krpc::schema::ProcedureCall scale_call_template();

    static ::krpc::schema::ProcedureCall set_scale_call_template();

    static ::krpc::schema::ProcedureCall size_call_template();

    static ::krpc::schema::ProcedureCall set_size_call_template();

    static ::krpc::schema::ProcedureCall upper_right_call_template();

    static ::krpc::schema::ProcedureCall set_upper_right_call_template();
  };

  /**
   * A view onto a panel that is larger than the space available for it, with scroll bars
   * to move around it.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   *
   * Add the elements to krpc::services::UI::ScrollView::content(), not to the scroll view itself. Giving
   * the content a layout and setting its size fitter to the preferred size is the
   * simplest way to have it grow to hold what is put in it.
   */
  class ScrollView : public ::krpc::RemoteObject<ScrollView> {
   public:
    ScrollView();
    ScrollView(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * The panel that is scrolled, which the elements to show are added to.
     */
    UI::Panel content();

    /**
     * Whether the view can be scrolled from side to side.
     */
    bool horizontal();

    /**
     * Whether the view can be scrolled from side to side.
     */
    void set_horizontal(bool value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * Whether the view can be scrolled up and down.
     */
    bool vertical();

    /**
     * Whether the view can be scrolled up and down.
     */
    void set_vertical(bool value);

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<UI::Panel> content_stream();

    ::krpc::Stream<bool> horizontal_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<bool> vertical_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall content_call();

    ::krpc::schema::ProcedureCall horizontal_call();

    ::krpc::schema::ProcedureCall set_horizontal_call(bool value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall vertical_call();

    ::krpc::schema::ProcedureCall set_vertical_call(bool value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall content_call_template();

    static ::krpc::schema::ProcedureCall horizontal_call_template();

    static ::krpc::schema::ProcedureCall set_horizontal_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall vertical_call_template();

    static ::krpc::schema::ProcedureCall set_vertical_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * Sizes a panel to fit what it contains, rather than the other way round.
   * See krpc::services::UI::Panel::size_fitter().
   */
  class SizeFitter : public ::krpc::RemoteObject<SizeFitter> {
   public:
    SizeFitter();
    SizeFitter(const ::krpc::Connection& connection, uint64_t id);

    /**
     * How the width of the panel is chosen.
     */
    UI::ContentSizeFit horizontal_fit();

    /**
     * How the width of the panel is chosen.
     */
    void set_horizontal_fit(UI::ContentSizeFit value);

    /**
     * How the height of the panel is chosen.
     */
    UI::ContentSizeFit vertical_fit();

    /**
     * How the height of the panel is chosen.
     */
    void set_vertical_fit(UI::ContentSizeFit value);

    ::krpc::Stream<UI::ContentSizeFit> horizontal_fit_stream();

    ::krpc::Stream<UI::ContentSizeFit> vertical_fit_stream();

    ::krpc::schema::ProcedureCall horizontal_fit_call();

    ::krpc::schema::ProcedureCall set_horizontal_fit_call(UI::ContentSizeFit value);

    ::krpc::schema::ProcedureCall vertical_fit_call();

    ::krpc::schema::ProcedureCall set_vertical_fit_call(UI::ContentSizeFit value);

    static ::krpc::schema::ProcedureCall horizontal_fit_call_template();

    static ::krpc::schema::ProcedureCall set_horizontal_fit_call_template();

    static ::krpc::schema::ProcedureCall vertical_fit_call_template();

    static ::krpc::schema::ProcedureCall set_vertical_fit_call_template();
  };

  /**
   * A control for choosing a number by dragging a handle along a track.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   */
  class Slider : public ::krpc::RemoteObject<Slider> {
   public:
    Slider();
    Slider(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * Whether the slider has been changed.
     *
     * This property is set to true when the user moves the slider, and not when a
     * client sets its value.
     * A client script should reset the property to false in order to detect subsequent changes.
     */
    bool changed();

    /**
     * Whether the slider has been changed.
     *
     * This property is set to true when the user moves the slider, and not when a
     * client sets its value.
     * A client script should reset the property to false in order to detect subsequent changes.
     */
    void set_changed(bool value);

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    StdLib::ColorRGBA color();

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    void set_color(StdLib::ColorRGBA value);

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    bool interactable();

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    void set_interactable(bool value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The value at the high end of the slider, which is its right hand end, or the
     * top of a vertical slider. Must not be less than krpc::services::UI::Slider::min().
     */
    float max();

    /**
     * The value at the high end of the slider, which is its right hand end, or the
     * top of a vertical slider. Must not be less than krpc::services::UI::Slider::min().
     */
    void set_max(float value);

    /**
     * The value at the low end of the slider, which is its left hand end, or the
     * bottom of a vertical slider. Must not be greater than krpc::services::UI::Slider::max().
     */
    float min();

    /**
     * The value at the low end of the slider, which is its left hand end, or the
     * bottom of a vertical slider. Must not be greater than krpc::services::UI::Slider::max().
     */
    void set_min(float value);

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    std::string tooltip();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    void set_tooltip(std::string value);

    /**
     * The value of the slider, between krpc::services::UI::Slider::min() and krpc::services::UI::Slider::max().
     * Setting a value outside the range is refused.
     */
    float value();

    /**
     * The value of the slider, between krpc::services::UI::Slider::min() and krpc::services::UI::Slider::max().
     * Setting a value outside the range is refused.
     */
    void set_value(float value);

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<bool> changed_stream();

    ::krpc::Stream<StdLib::ColorRGBA> color_stream();

    ::krpc::Stream<bool> interactable_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<float> max_stream();

    ::krpc::Stream<float> min_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<std::string> tooltip_stream();

    ::krpc::Stream<float> value_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall changed_call();

    ::krpc::schema::ProcedureCall set_changed_call(bool value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGBA value);

    ::krpc::schema::ProcedureCall interactable_call();

    ::krpc::schema::ProcedureCall set_interactable_call(bool value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall max_call();

    ::krpc::schema::ProcedureCall set_max_call(float value);

    ::krpc::schema::ProcedureCall min_call();

    ::krpc::schema::ProcedureCall set_min_call(float value);

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall tooltip_call();

    ::krpc::schema::ProcedureCall set_tooltip_call(std::string value);

    ::krpc::schema::ProcedureCall value_call();

    ::krpc::schema::ProcedureCall set_value_call(float value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall changed_call_template();

    static ::krpc::schema::ProcedureCall set_changed_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall interactable_call_template();

    static ::krpc::schema::ProcedureCall set_interactable_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall max_call_template();

    static ::krpc::schema::ProcedureCall set_max_call_template();

    static ::krpc::schema::ProcedureCall min_call_template();

    static ::krpc::schema::ProcedureCall set_min_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall tooltip_call_template();

    static ::krpc::schema::ProcedureCall set_tooltip_call_template();

    static ::krpc::schema::ProcedureCall value_call_template();

    static ::krpc::schema::ProcedureCall set_value_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A text label.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   */
  class Text : public ::krpc::RemoteObject<Text> {
   public:
    Text();
    Text(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * Alignment.
     */
    UI::TextAnchor alignment();

    /**
     * Alignment.
     */
    void set_alignment(UI::TextAnchor value);

    /**
     * A list of all available fonts.
     */
    std::vector<std::string> available_fonts();

    /**
     * The color the text is drawn in.
     */
    StdLib::ColorRGBA color();

    /**
     * The color the text is drawn in.
     */
    void set_color(StdLib::ColorRGBA value);

    /**
     * The text string
     */
    std::string content();

    /**
     * The text string
     */
    void set_content(std::string value);

    /**
     * Name of the font
     *
     * Empty if the game provided no font to draw the text with, in which case it is
     * not drawn. See krpc::services::UI::Text::available_fonts() for the names that can be set.
     */
    std::string font();

    /**
     * Name of the font
     *
     * Empty if the game provided no font to draw the text with, in which case it is
     * not drawn. See krpc::services::UI::Text::available_fonts() for the names that can be set.
     */
    void set_font(std::string value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * Line spacing.
     */
    float line_spacing();

    /**
     * Line spacing.
     */
    void set_line_spacing(float value);

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * Font size.
     */
    int32_t size();

    /**
     * Font size.
     */
    void set_size(int32_t value);

    /**
     * Font style.
     */
    UI::FontStyle style();

    /**
     * Font style.
     */
    void set_style(UI::FontStyle value);

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    /**
     * Whether the text wraps onto further lines when it is wider than the space it
     * has. Text that does not wrap carries on past the edge, and its preferred size
     * is that of a single line, so a changing value leaves a layout in place.
     */
    bool word_wrap();

    /**
     * Whether the text wraps onto further lines when it is wider than the space it
     * has. Text that does not wrap carries on past the edge, and its preferred size
     * is that of a single line, so a changing value leaves a layout in place.
     */
    void set_word_wrap(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<UI::TextAnchor> alignment_stream();

    ::krpc::Stream<std::vector<std::string>> available_fonts_stream();

    ::krpc::Stream<StdLib::ColorRGBA> color_stream();

    ::krpc::Stream<std::string> content_stream();

    ::krpc::Stream<std::string> font_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<float> line_spacing_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<int32_t> size_stream();

    ::krpc::Stream<UI::FontStyle> style_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::Stream<bool> word_wrap_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall alignment_call();

    ::krpc::schema::ProcedureCall set_alignment_call(UI::TextAnchor value);

    ::krpc::schema::ProcedureCall available_fonts_call();

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGBA value);

    ::krpc::schema::ProcedureCall content_call();

    ::krpc::schema::ProcedureCall set_content_call(std::string value);

    ::krpc::schema::ProcedureCall font_call();

    ::krpc::schema::ProcedureCall set_font_call(std::string value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall line_spacing_call();

    ::krpc::schema::ProcedureCall set_line_spacing_call(float value);

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall size_call();

    ::krpc::schema::ProcedureCall set_size_call(int32_t value);

    ::krpc::schema::ProcedureCall style_call();

    ::krpc::schema::ProcedureCall set_style_call(UI::FontStyle value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    ::krpc::schema::ProcedureCall word_wrap_call();

    ::krpc::schema::ProcedureCall set_word_wrap_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall alignment_call_template();

    static ::krpc::schema::ProcedureCall set_alignment_call_template();

    static ::krpc::schema::ProcedureCall available_fonts_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall content_call_template();

    static ::krpc::schema::ProcedureCall set_content_call_template();

    static ::krpc::schema::ProcedureCall font_call_template();

    static ::krpc::schema::ProcedureCall set_font_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall line_spacing_call_template();

    static ::krpc::schema::ProcedureCall set_line_spacing_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall size_call_template();

    static ::krpc::schema::ProcedureCall set_size_call_template();

    static ::krpc::schema::ProcedureCall style_call_template();

    static ::krpc::schema::ProcedureCall set_style_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();

    static ::krpc::schema::ProcedureCall word_wrap_call_template();

    static ::krpc::schema::ProcedureCall set_word_wrap_call_template();
  };

  /**
   * A control that is either checked or not.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   *
   * On its own a toggle is a check box. Put several of them in the same
   * krpc::services::UI::ToggleGroup and they become radio buttons, as only one toggle in a
   * group can be checked at a time.
   */
  class Toggle : public ::krpc::RemoteObject<Toggle> {
   public:
    Toggle();
    Toggle(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * Whether the toggle has been changed.
     *
     * This property is set to true when the user changes the toggle, and not when a
     * client checks or unchecks it.
     * A client script should reset the property to false in order to detect subsequent changes.
     */
    bool changed();

    /**
     * Whether the toggle has been changed.
     *
     * This property is set to true when the user changes the toggle, and not when a
     * client checks or unchecks it.
     * A client script should reset the property to false in order to detect subsequent changes.
     */
    void set_changed(bool value);

    /**
     * Whether the toggle is checked.
     *
     * Checking a toggle that belongs to a krpc::services::UI::ToggleGroup unchecks the rest
     * of that group, whether or not it is on the screen.
     */
    bool checked();

    /**
     * Whether the toggle is checked.
     *
     * Checking a toggle that belongs to a krpc::services::UI::ToggleGroup unchecks the rest
     * of that group, whether or not it is on the screen.
     */
    void set_checked(bool value);

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    StdLib::ColorRGBA color();

    /**
     * The color the control is tinted with. White, the default, leaves the control drawn
     * as the skin has it.
     *
     * The tint multiplies the sprite the control is drawn with, in every state, so
     * a control can show a state of its own, an engaged autopilot for instance, by
     * color. It is applied to the part of the control that responds to the user:
     * the body of a button, dropdown or input field, the box of a toggle, and the
     * handle of a slider. A control's label is tinted through the color of its
     * text.
     */
    void set_color(StdLib::ColorRGBA value);

    /**
     * The group that the toggle belongs to, or `null` if it does not belong to one.
     *
     * Only one toggle in a group can be checked at a time, so a group turns a set of
     * toggles into radio buttons. A group does not have to contain the toggles, so
     * they can be grouped independently of how they are laid out.
     */
    std::optional<UI::ToggleGroup> group();

    /**
     * The group that the toggle belongs to, or `null` if it does not belong to one.
     *
     * Only one toggle in a group can be checked at a time, so a group turns a set of
     * toggles into radio buttons. A group does not have to contain the toggles, so
     * they can be grouped independently of how they are laid out.
     */
    void set_group(std::optional<UI::ToggleGroup> value);

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    bool interactable();

    /**
     * Whether the control responds to the user.
     *
     * A control that is not interactable is drawn grayed out and ignores the user,
     * but is still visible. Set its visibility to false to hide it instead.
     */
    void set_interactable(bool value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * The text for the toggle.
     */
    UI::Text text();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    std::string tooltip();

    /**
     * A short piece of text shown beside the pointer while it rests on the
     * control. Empty, the default, shows nothing.
     */
    void set_tooltip(std::string value);

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<bool> changed_stream();

    ::krpc::Stream<bool> checked_stream();

    ::krpc::Stream<StdLib::ColorRGBA> color_stream();

    ::krpc::Stream<std::optional<UI::ToggleGroup>> group_stream();

    ::krpc::Stream<bool> interactable_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<UI::Text> text_stream();

    ::krpc::Stream<std::string> tooltip_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall changed_call();

    ::krpc::schema::ProcedureCall set_changed_call(bool value);

    ::krpc::schema::ProcedureCall checked_call();

    ::krpc::schema::ProcedureCall set_checked_call(bool value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGBA value);

    ::krpc::schema::ProcedureCall group_call();

    ::krpc::schema::ProcedureCall set_group_call(std::optional<UI::ToggleGroup> value);

    ::krpc::schema::ProcedureCall interactable_call();

    ::krpc::schema::ProcedureCall set_interactable_call(bool value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall text_call();

    ::krpc::schema::ProcedureCall tooltip_call();

    ::krpc::schema::ProcedureCall set_tooltip_call(std::string value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall changed_call_template();

    static ::krpc::schema::ProcedureCall set_changed_call_template();

    static ::krpc::schema::ProcedureCall checked_call_template();

    static ::krpc::schema::ProcedureCall set_checked_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall group_call_template();

    static ::krpc::schema::ProcedureCall set_group_call_template();

    static ::krpc::schema::ProcedureCall interactable_call_template();

    static ::krpc::schema::ProcedureCall set_interactable_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall text_call_template();

    static ::krpc::schema::ProcedureCall tooltip_call_template();

    static ::krpc::schema::ProcedureCall set_tooltip_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A set of toggles of which only one can be checked at a time, which is what turns
   * a set of krpc::services::UI::Toggle controls into radio buttons.
   * Added to a krpc::services::UI::Canvas or a krpc::services::UI::Panel.
   *
   * A group does not contain its toggles, it only refers to them, so toggles can be
   * grouped independently of how they are laid out. A column of radio buttons in a grid
   * of them is one group, even though each row is laid out separately.
   */
  class ToggleGroup : public ::krpc::RemoteObject<ToggleGroup> {
   public:
    ToggleGroup();
    ToggleGroup(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the UI object.
     */
    void remove();

    /**
     * Whether all of the toggles in the group are allowed to be unchecked at once.
     *
     * When this is false, the user cannot clear the checked toggle, they can only
     * check a different one. It does not stop a client setting
     * krpc::services::UI::Toggle::checked(), which is obeyed either way.
     * A group starts out with no toggle checked either way.
     */
    bool allow_switch_off();

    /**
     * Whether all of the toggles in the group are allowed to be unchecked at once.
     *
     * When this is false, the user cannot clear the checked toggle, they can only
     * check a different one. It does not stop a client setting
     * krpc::services::UI::Toggle::checked(), which is obeyed either way.
     * A group starts out with no toggle checked either way.
     */
    void set_allow_switch_off(bool value);

    /**
     * How much space the UI object asks a layout for.
     *
     * Only has an effect when the object is in a panel that has a layout. A canvas is
     * not inside a layout and does not have one.
     */
    UI::LayoutElement layout_element();

    /**
     * The rect transform for the UI object.
     */
    UI::RectTransform rect_transform();

    /**
     * The toggle in the group that is checked, or `null` if none of them are.
     */
    std::optional<UI::Toggle> selected();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    bool visible();

    /**
     * Whether the UI object is visible.
     *
     * This is the object's own setting, which is what it was last set to. An object is
     * only drawn when everything it is inside is visible as well, so an interface can
     * be built with its parts visible, inside a panel that is not, and shown all at
     * once by making that panel visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<bool> allow_switch_off_stream();

    ::krpc::Stream<UI::LayoutElement> layout_element_stream();

    ::krpc::Stream<UI::RectTransform> rect_transform_stream();

    ::krpc::Stream<std::optional<UI::Toggle>> selected_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall allow_switch_off_call();

    ::krpc::schema::ProcedureCall set_allow_switch_off_call(bool value);

    ::krpc::schema::ProcedureCall layout_element_call();

    ::krpc::schema::ProcedureCall rect_transform_call();

    ::krpc::schema::ProcedureCall selected_call();

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall allow_switch_off_call_template();

    static ::krpc::schema::ProcedureCall set_allow_switch_off_call_template();

    static ::krpc::schema::ProcedureCall layout_element_call_template();

    static ::krpc::schema::ProcedureCall rect_transform_call_template();

    static ::krpc::schema::ProcedureCall selected_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * The gap left inside each edge of a layout, in whole pixels.
   *
   * See krpc::services::UI::Layout::padding().
   */
  struct Padding {
    /**
     * The gap inside the left edge.
     */
    int32_t left;
    /**
     * The gap inside the right edge.
     */
    int32_t right;
    /**
     * The gap inside the top edge.
     */
    int32_t top;
    /**
     * The gap inside the bottom edge.
     */
    int32_t bottom;

    Padding() : left(), right(), top(), bottom() {}

    Padding(int32_t left, int32_t right, int32_t top, int32_t bottom) :
left(left), right(right), top(top), bottom(bottom) {}

    bool operator==(const Padding& other) const {
      return this->left == other.left && this->right == other.right && this->top == other.top && this->bottom == other.bottom;
    }

    bool operator!=(const Padding& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const Padding& other) const {
      if (left < other.left)
        return true;
      if (other.left < left)
        return false;
      if (right < other.right)
        return true;
      if (other.right < right)
        return false;
      if (top < other.top)
        return true;
      if (other.top < top)
        return false;
      if (bottom < other.bottom)
        return true;
      return false;
    }

    bool operator>(const Padding& other) const {
      return other < *this;
    }

    bool operator<=(const Padding& other) const {
      return !(other < *this);
    }

    bool operator>=(const Padding& other) const {
      return !(*this < other);
    }
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::UI::ContentSizeFit& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::UI::FontStyle& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::UI::GridConstraint& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::UI::InputContentType& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::UI::MessagePosition& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::UI::PanelStyle& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::UI::TextAlignment& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::UI::TextAnchor& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::UI::Padding& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.left));
    structMessage.add_items(encode_item(value.right));
    structMessage.add_items(encode_item(value.top));
    structMessage.add_items(encode_item(value.bottom));
    return krpc::encoder::encode(structMessage);
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::UI::ContentSizeFit& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::UI::ContentSizeFit>(x);
  }

  inline void decode(services::UI::FontStyle& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::UI::FontStyle>(x);
  }

  inline void decode(services::UI::GridConstraint& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::UI::GridConstraint>(x);
  }

  inline void decode(services::UI::InputContentType& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::UI::InputContentType>(x);
  }

  inline void decode(services::UI::MessagePosition& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::UI::MessagePosition>(x);
  }

  inline void decode(services::UI::PanelStyle& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::UI::PanelStyle>(x);
  }

  inline void decode(services::UI::TextAlignment& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::UI::TextAlignment>(x);
  }

  inline void decode(services::UI::TextAnchor& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::UI::TextAnchor>(x);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::UI::Padding& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 4)
      throw EncodingError("Value for Padding does not have all of its fields");
    decode_item(value.left, structMessage.items(0), connection);
    decode_item(value.right, structMessage.items(1), connection);
    decode_item(value.top, structMessage.items(2), connection);
    decode_item(value.bottom, structMessage.items(3), connection);
  }

}  // namespace decoder

inline std::size_t hash_value(const services::UI::Padding& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.left));
  hash_combine(&seed, hash_value(value.right));
  hash_combine(&seed, hash_value(value.top));
  hash_combine(&seed, hash_value(value.bottom));
  return seed;
}

// A collection encoder or decoder calls encode and decode on the type it contains
// without qualifying them. The ones above are declared after those templates, so
// argument dependent lookup is what reaches them. It searches the namespace that
// encloses the type, which is this one. These name the same functions here, as a
// second function with the same signature is ambiguous to a compiler that finds both.
namespace services {
  using krpc::encoder::encode;
  using krpc::decoder::decode;
  using krpc::hash_value;
}  // namespace services

namespace services {

inline UI::UI(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline UI::Canvas UI::add_canvas() {
  auto _data = this->_connection.invoke("UI", "AddCanvas", {}, ::krpc::Connection::Returns::value);
  UI::Canvas _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::clear(bool client_only = false) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(client_only));
  this->_connection.invoke("UI", "Clear", _args, ::krpc::Connection::Returns::value);
}

inline void UI::message(std::string content, float duration = 1.0f, UI::MessagePosition position = UI::MessagePosition::top_center, StdLib::ColorRGBA color = StdLib::ColorRGBA{1.0f, 0.92f, 0.016f, 1.0f}, float size = 2e+01f) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(duration));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(color));
  _args.push_back(encoder::encode_arg(size));
  this->_connection.invoke("UI", "Message", _args, ::krpc::Connection::Returns::value);
}

inline UI::Canvas UI::stock_canvas() {
  auto _data = this->_connection.invoke("UI", "get_StockCanvas", {}, ::krpc::Connection::Returns::value);
  UI::Canvas _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<UI::Canvas> UI::add_canvas_stream() {
  return ::krpc::Stream<UI::Canvas>(this->_connection, this->_connection.build_call("UI", "AddCanvas"));
}

inline ::krpc::Stream<void> UI::clear_stream(bool client_only = false) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(client_only));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Clear", _args));
}

inline ::krpc::Stream<void> UI::message_stream(std::string content, float duration = 1.0f, UI::MessagePosition position = UI::MessagePosition::top_center, StdLib::ColorRGBA color = StdLib::ColorRGBA{1.0f, 0.92f, 0.016f, 1.0f}, float size = 2e+01f) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(duration));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(color));
  _args.push_back(encoder::encode_arg(size));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Message", _args));
}

inline ::krpc::Stream<UI::Canvas> UI::stock_canvas_stream() {
  return ::krpc::Stream<UI::Canvas>(this->_connection, this->_connection.build_call("UI", "get_StockCanvas"));
}

inline ::krpc::schema::ProcedureCall UI::add_canvas_call() {
  return this->_connection.build_call("UI", "AddCanvas");
}

inline ::krpc::schema::ProcedureCall UI::clear_call(bool client_only = false) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(client_only));
  return this->_connection.build_call("UI", "Clear", _args);
}

inline ::krpc::schema::ProcedureCall UI::message_call(std::string content, float duration = 1.0f, UI::MessagePosition position = UI::MessagePosition::top_center, StdLib::ColorRGBA color = StdLib::ColorRGBA{1.0f, 0.92f, 0.016f, 1.0f}, float size = 2e+01f) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(duration));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(color));
  _args.push_back(encoder::encode_arg(size));
  return this->_connection.build_call("UI", "Message", _args);
}

inline ::krpc::schema::ProcedureCall UI::stock_canvas_call() {
  return this->_connection.build_call("UI", "get_StockCanvas");
}

inline ::krpc::schema::ProcedureCall UI::add_canvas_call_template() {
  return ::krpc::Connection::build_call("UI", "AddCanvas");
}

inline ::krpc::schema::ProcedureCall UI::clear_call_template() {
  return ::krpc::Connection::build_call("UI", "Clear");
}

inline ::krpc::schema::ProcedureCall UI::message_call_template() {
  return ::krpc::Connection::build_call("UI", "Message");
}

inline ::krpc::schema::ProcedureCall UI::stock_canvas_call_template() {
  return ::krpc::Connection::build_call("UI", "get_StockCanvas");
}

inline UI::Button::Button():
  RemoteObject("UI::Button") {}

inline UI::Button::Button(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Button", id) {}

inline void UI::Button::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Button_Remove", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Button::clicked() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_Clicked", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Button::set_clicked(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Button_set_Clicked", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGBA UI::Button::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Button::set_color(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Button_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Button::interactable() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_Interactable", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Button::set_interactable(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Button_set_Interactable", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::Button::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool UI::Button::pressed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_Pressed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::RectTransform UI::Button::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Text UI::Button::text() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_Text", _args, ::krpc::Connection::Returns::value);
  UI::Text _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string UI::Button::tooltip() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_Tooltip", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Button::set_tooltip(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Button_set_Tooltip", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Button::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Button_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Button::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Button_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::Button::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Button_Remove", _args));
}

inline ::krpc::Stream<bool> UI::Button::clicked_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Button_get_Clicked", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> UI::Button::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("UI", "Button_get_Color", _args));
}

inline ::krpc::Stream<bool> UI::Button::interactable_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Button_get_Interactable", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::Button::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "Button_get_LayoutElement", _args));
}

inline ::krpc::Stream<bool> UI::Button::pressed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Button_get_Pressed", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::Button::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "Button_get_RectTransform", _args));
}

inline ::krpc::Stream<UI::Text> UI::Button::text_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Text>(this->_connection, this->_connection.build_call("UI", "Button_get_Text", _args));
}

inline ::krpc::Stream<std::string> UI::Button::tooltip_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "Button_get_Tooltip", _args));
}

inline ::krpc::Stream<bool> UI::Button::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Button_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::Button::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::clicked_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_Clicked", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::set_clicked_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Button_set_Clicked", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::set_color_call(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Button_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::interactable_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::set_interactable_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Button_set_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::pressed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_Pressed", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::text_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_Text", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::tooltip_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::set_tooltip_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Button_set_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Button_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Button_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Button::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_Remove");
}

inline ::krpc::schema::ProcedureCall UI::Button::clicked_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_Clicked");
}

inline ::krpc::schema::ProcedureCall UI::Button::set_clicked_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_set_Clicked");
}

inline ::krpc::schema::ProcedureCall UI::Button::color_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_Color");
}

inline ::krpc::schema::ProcedureCall UI::Button::set_color_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_set_Color");
}

inline ::krpc::schema::ProcedureCall UI::Button::interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::Button::set_interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_set_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::Button::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::Button::pressed_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_Pressed");
}

inline ::krpc::schema::ProcedureCall UI::Button::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::Button::text_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_Text");
}

inline ::krpc::schema::ProcedureCall UI::Button::tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::Button::set_tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_set_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::Button::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Button::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Button_set_Visible");
}

inline UI::Canvas::Canvas():
  RemoteObject("UI::Canvas") {}

inline UI::Canvas::Canvas(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Canvas", id) {}

inline UI::Button UI::Canvas::add_button(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddButton", _args, ::krpc::Connection::Returns::value);
  UI::Button _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Dropdown UI::Canvas::add_dropdown(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddDropdown", _args, ::krpc::Connection::Returns::value);
  UI::Dropdown _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Image UI::Canvas::add_image(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddImage", _args, ::krpc::Connection::Returns::value);
  UI::Image _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::InputField UI::Canvas::add_input_field(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddInputField", _args, ::krpc::Connection::Returns::value);
  UI::InputField _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Panel UI::Canvas::add_panel(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddPanel", _args, ::krpc::Connection::Returns::value);
  UI::Panel _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::ScrollView UI::Canvas::add_scroll_view(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddScrollView", _args, ::krpc::Connection::Returns::value);
  UI::ScrollView _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Slider UI::Canvas::add_slider(bool vertical = false, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(vertical));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddSlider", _args, ::krpc::Connection::Returns::value);
  UI::Slider _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Text UI::Canvas::add_text(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddText", _args, ::krpc::Connection::Returns::value);
  UI::Text _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Toggle UI::Canvas::add_toggle(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Canvas_AddToggle", _args, ::krpc::Connection::Returns::value);
  UI::Toggle _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::ToggleGroup UI::Canvas::add_toggle_group() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Canvas_AddToggleGroup", _args, ::krpc::Connection::Returns::value);
  UI::ToggleGroup _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Canvas::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Canvas_Remove", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::Canvas::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Canvas_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::RectTransform UI::Canvas::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Canvas_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool UI::Canvas::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Canvas_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Canvas::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Canvas_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<UI::Button> UI::Canvas::add_button_stream(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Button>(this->_connection, this->_connection.build_call("UI", "Canvas_AddButton", _args));
}

inline ::krpc::Stream<UI::Dropdown> UI::Canvas::add_dropdown_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Dropdown>(this->_connection, this->_connection.build_call("UI", "Canvas_AddDropdown", _args));
}

inline ::krpc::Stream<UI::Image> UI::Canvas::add_image_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Image>(this->_connection, this->_connection.build_call("UI", "Canvas_AddImage", _args));
}

inline ::krpc::Stream<UI::InputField> UI::Canvas::add_input_field_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::InputField>(this->_connection, this->_connection.build_call("UI", "Canvas_AddInputField", _args));
}

inline ::krpc::Stream<UI::Panel> UI::Canvas::add_panel_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Panel>(this->_connection, this->_connection.build_call("UI", "Canvas_AddPanel", _args));
}

inline ::krpc::Stream<UI::ScrollView> UI::Canvas::add_scroll_view_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::ScrollView>(this->_connection, this->_connection.build_call("UI", "Canvas_AddScrollView", _args));
}

inline ::krpc::Stream<UI::Slider> UI::Canvas::add_slider_stream(bool vertical = false, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(vertical));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Slider>(this->_connection, this->_connection.build_call("UI", "Canvas_AddSlider", _args));
}

inline ::krpc::Stream<UI::Text> UI::Canvas::add_text_stream(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Text>(this->_connection, this->_connection.build_call("UI", "Canvas_AddText", _args));
}

inline ::krpc::Stream<UI::Toggle> UI::Canvas::add_toggle_stream(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Toggle>(this->_connection, this->_connection.build_call("UI", "Canvas_AddToggle", _args));
}

inline ::krpc::Stream<UI::ToggleGroup> UI::Canvas::add_toggle_group_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::ToggleGroup>(this->_connection, this->_connection.build_call("UI", "Canvas_AddToggleGroup", _args));
}

inline ::krpc::Stream<void> UI::Canvas::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Canvas_Remove", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::Canvas::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "Canvas_get_LayoutElement", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::Canvas::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "Canvas_get_RectTransform", _args));
}

inline ::krpc::Stream<bool> UI::Canvas::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Canvas_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_button_call(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddButton", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_dropdown_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddDropdown", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_image_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddImage", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_input_field_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddInputField", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_panel_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddPanel", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_scroll_view_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddScrollView", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_slider_call(bool vertical = false, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(vertical));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddSlider", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_text_call(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddText", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_toggle_call(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Canvas_AddToggle", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_toggle_group_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Canvas_AddToggleGroup", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Canvas_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Canvas_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Canvas_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Canvas_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Canvas_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_button_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddButton");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_dropdown_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddDropdown");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_image_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddImage");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_input_field_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddInputField");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_panel_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddPanel");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_scroll_view_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddScrollView");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_slider_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddSlider");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_text_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddText");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_toggle_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddToggle");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::add_toggle_group_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_AddToggleGroup");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_Remove");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Canvas::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Canvas_set_Visible");
}

inline UI::Dropdown::Dropdown():
  RemoteObject("UI::Dropdown") {}

inline UI::Dropdown::Dropdown(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Dropdown", id) {}

inline void UI::Dropdown::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Dropdown_Remove", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Dropdown::changed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_Changed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Dropdown::set_changed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Dropdown_set_Changed", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGBA UI::Dropdown::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Dropdown::set_color(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Dropdown_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Dropdown::interactable() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_Interactable", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Dropdown::set_interactable(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Dropdown_set_Interactable", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::Dropdown::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<std::string> UI::Dropdown::options() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_Options", _args, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Dropdown::set_options(std::vector<std::string> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Dropdown_set_Options", _args, ::krpc::Connection::Returns::value);
}

inline UI::RectTransform UI::Dropdown::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t UI::Dropdown::selected_index() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_SelectedIndex", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Dropdown::set_selected_index(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Dropdown_set_SelectedIndex", _args, ::krpc::Connection::Returns::value);
}

inline std::string UI::Dropdown::tooltip() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_Tooltip", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Dropdown::set_tooltip(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Dropdown_set_Tooltip", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Dropdown::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Dropdown_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Dropdown::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Dropdown_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::Dropdown::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Dropdown_Remove", _args));
}

inline ::krpc::Stream<bool> UI::Dropdown::changed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_Changed", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> UI::Dropdown::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_Color", _args));
}

inline ::krpc::Stream<bool> UI::Dropdown::interactable_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_Interactable", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::Dropdown::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_LayoutElement", _args));
}

inline ::krpc::Stream<std::vector<std::string>> UI::Dropdown::options_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_Options", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::Dropdown::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_RectTransform", _args));
}

inline ::krpc::Stream<int32_t> UI::Dropdown::selected_index_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_SelectedIndex", _args));
}

inline ::krpc::Stream<std::string> UI::Dropdown::tooltip_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_Tooltip", _args));
}

inline ::krpc::Stream<bool> UI::Dropdown::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Dropdown_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::changed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_Changed", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_changed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Dropdown_set_Changed", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_color_call(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Dropdown_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::interactable_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_interactable_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Dropdown_set_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::options_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_Options", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_options_call(std::vector<std::string> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Dropdown_set_Options", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::selected_index_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_SelectedIndex", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_selected_index_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Dropdown_set_SelectedIndex", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::tooltip_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_tooltip_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Dropdown_set_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Dropdown_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Dropdown_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_Remove");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::changed_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_Changed");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_changed_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_set_Changed");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::color_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_Color");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_color_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_set_Color");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_set_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::options_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_Options");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_options_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_set_Options");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::selected_index_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_SelectedIndex");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_selected_index_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_set_SelectedIndex");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_set_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Dropdown::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Dropdown_set_Visible");
}

inline UI::Image::Image():
  RemoteObject("UI::Image") {}

inline UI::Image::Image(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Image", id) {}

inline void UI::Image::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Image_Remove", _args, ::krpc::Connection::Returns::value);
}

inline void UI::Image::set_pixels(std::string data, int32_t width, int32_t height) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(data));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  this->_connection.invoke("UI", "Image_SetPixels", _args, ::krpc::Connection::Returns::value);
}

inline void UI::Image::update_pixels(std::string data, int32_t x, int32_t y, int32_t width, int32_t height) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(6);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(data));
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  this->_connection.invoke("UI", "Image_UpdatePixels", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGBA UI::Image::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Image_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Image::set_color(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Image_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::string UI::Image::content() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Image_get_Content", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Image::set_content(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Image_set_Content", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::Image::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Image_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::RectTransform UI::Image::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Image_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool UI::Image::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Image_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Image::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Image_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::Image::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Image_Remove", _args));
}

inline ::krpc::Stream<void> UI::Image::set_pixels_stream(std::string data, int32_t width, int32_t height) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(data));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Image_SetPixels", _args));
}

inline ::krpc::Stream<void> UI::Image::update_pixels_stream(std::string data, int32_t x, int32_t y, int32_t width, int32_t height) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(6);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(data));
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Image_UpdatePixels", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> UI::Image::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("UI", "Image_get_Color", _args));
}

inline ::krpc::Stream<std::string> UI::Image::content_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "Image_get_Content", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::Image::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "Image_get_LayoutElement", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::Image::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "Image_get_RectTransform", _args));
}

inline ::krpc::Stream<bool> UI::Image::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Image_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::Image::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Image_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::set_pixels_call(std::string data, int32_t width, int32_t height) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(data));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  return this->_connection.build_call("UI", "Image_SetPixels", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::update_pixels_call(std::string data, int32_t x, int32_t y, int32_t width, int32_t height) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(6);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(data));
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  return this->_connection.build_call("UI", "Image_UpdatePixels", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Image_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::set_color_call(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Image_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::content_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Image_get_Content", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::set_content_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Image_set_Content", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Image_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Image_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Image_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Image_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Image::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_Remove");
}

inline ::krpc::schema::ProcedureCall UI::Image::set_pixels_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_SetPixels");
}

inline ::krpc::schema::ProcedureCall UI::Image::update_pixels_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_UpdatePixels");
}

inline ::krpc::schema::ProcedureCall UI::Image::color_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_get_Color");
}

inline ::krpc::schema::ProcedureCall UI::Image::set_color_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_set_Color");
}

inline ::krpc::schema::ProcedureCall UI::Image::content_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_get_Content");
}

inline ::krpc::schema::ProcedureCall UI::Image::set_content_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_set_Content");
}

inline ::krpc::schema::ProcedureCall UI::Image::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::Image::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::Image::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Image::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Image_set_Visible");
}

inline UI::InputField::InputField():
  RemoteObject("UI::InputField") {}

inline UI::InputField::InputField(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::InputField", id) {}

inline void UI::InputField::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "InputField_Remove", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::InputField::changed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_Changed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_changed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_Changed", _args, ::krpc::Connection::Returns::value);
}

inline int32_t UI::InputField::character_limit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_CharacterLimit", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_character_limit(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_CharacterLimit", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGBA UI::InputField::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_color(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline UI::InputContentType UI::InputField::content_type() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_ContentType", _args, ::krpc::Connection::Returns::value);
  UI::InputContentType _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_content_type(UI::InputContentType value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_ContentType", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::InputField::interactable() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_Interactable", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_interactable(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_Interactable", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::InputField::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Text UI::InputField::placeholder() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_Placeholder", _args, ::krpc::Connection::Returns::value);
  UI::Text _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool UI::InputField::read_only() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_ReadOnly", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_read_only(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_ReadOnly", _args, ::krpc::Connection::Returns::value);
}

inline UI::RectTransform UI::InputField::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Text UI::InputField::text() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_Text", _args, ::krpc::Connection::Returns::value);
  UI::Text _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string UI::InputField::tooltip() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_Tooltip", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_tooltip(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_Tooltip", _args, ::krpc::Connection::Returns::value);
}

inline std::string UI::InputField::value() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_Value", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_value(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_Value", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::InputField::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "InputField_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::InputField::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "InputField_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::InputField::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "InputField_Remove", _args));
}

inline ::krpc::Stream<bool> UI::InputField::changed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "InputField_get_Changed", _args));
}

inline ::krpc::Stream<int32_t> UI::InputField::character_limit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("UI", "InputField_get_CharacterLimit", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> UI::InputField::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("UI", "InputField_get_Color", _args));
}

inline ::krpc::Stream<UI::InputContentType> UI::InputField::content_type_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::InputContentType>(this->_connection, this->_connection.build_call("UI", "InputField_get_ContentType", _args));
}

inline ::krpc::Stream<bool> UI::InputField::interactable_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "InputField_get_Interactable", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::InputField::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "InputField_get_LayoutElement", _args));
}

inline ::krpc::Stream<UI::Text> UI::InputField::placeholder_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Text>(this->_connection, this->_connection.build_call("UI", "InputField_get_Placeholder", _args));
}

inline ::krpc::Stream<bool> UI::InputField::read_only_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "InputField_get_ReadOnly", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::InputField::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "InputField_get_RectTransform", _args));
}

inline ::krpc::Stream<UI::Text> UI::InputField::text_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Text>(this->_connection, this->_connection.build_call("UI", "InputField_get_Text", _args));
}

inline ::krpc::Stream<std::string> UI::InputField::tooltip_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "InputField_get_Tooltip", _args));
}

inline ::krpc::Stream<std::string> UI::InputField::value_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "InputField_get_Value", _args));
}

inline ::krpc::Stream<bool> UI::InputField::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "InputField_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::InputField::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::changed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_Changed", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_changed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_Changed", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::character_limit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_CharacterLimit", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_character_limit_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_CharacterLimit", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_color_call(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::content_type_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_ContentType", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_content_type_call(UI::InputContentType value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_ContentType", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::interactable_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_interactable_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::placeholder_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_Placeholder", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::read_only_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_ReadOnly", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_read_only_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_ReadOnly", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::text_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_Text", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::tooltip_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_tooltip_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::value_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_Value", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_value_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_Value", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "InputField_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "InputField_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::InputField::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_Remove");
}

inline ::krpc::schema::ProcedureCall UI::InputField::changed_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_Changed");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_changed_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_Changed");
}

inline ::krpc::schema::ProcedureCall UI::InputField::character_limit_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_CharacterLimit");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_character_limit_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_CharacterLimit");
}

inline ::krpc::schema::ProcedureCall UI::InputField::color_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_Color");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_color_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_Color");
}

inline ::krpc::schema::ProcedureCall UI::InputField::content_type_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_ContentType");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_content_type_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_ContentType");
}

inline ::krpc::schema::ProcedureCall UI::InputField::interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::InputField::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::InputField::placeholder_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_Placeholder");
}

inline ::krpc::schema::ProcedureCall UI::InputField::read_only_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_ReadOnly");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_read_only_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_ReadOnly");
}

inline ::krpc::schema::ProcedureCall UI::InputField::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::InputField::text_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_Text");
}

inline ::krpc::schema::ProcedureCall UI::InputField::tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::InputField::value_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_Value");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_value_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_Value");
}

inline ::krpc::schema::ProcedureCall UI::InputField::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::InputField::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "InputField_set_Visible");
}

inline UI::Layout::Layout():
  RemoteObject("UI::Layout") {}

inline UI::Layout::Layout(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Layout", id) {}

inline std::tuple<double, double> UI::Layout::cell_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Layout_get_CellSize", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Layout::set_cell_size(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Layout_set_CellSize", _args, ::krpc::Connection::Returns::value);
}

inline UI::TextAnchor UI::Layout::child_alignment() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Layout_get_ChildAlignment", _args, ::krpc::Connection::Returns::value);
  UI::TextAnchor _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Layout::set_child_alignment(UI::TextAnchor value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Layout_set_ChildAlignment", _args, ::krpc::Connection::Returns::value);
}

inline UI::GridConstraint UI::Layout::constraint() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Layout_get_Constraint", _args, ::krpc::Connection::Returns::value);
  UI::GridConstraint _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Layout::set_constraint(UI::GridConstraint value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Layout_set_Constraint", _args, ::krpc::Connection::Returns::value);
}

inline int32_t UI::Layout::constraint_count() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Layout_get_ConstraintCount", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Layout::set_constraint_count(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Layout_set_ConstraintCount", _args, ::krpc::Connection::Returns::value);
}

inline UI::Padding UI::Layout::padding() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Layout_get_Padding", _args, ::krpc::Connection::Returns::value);
  UI::Padding _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Layout::set_padding(UI::Padding value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Layout_set_Padding", _args, ::krpc::Connection::Returns::value);
}

inline float UI::Layout::spacing() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Layout_get_Spacing", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Layout::set_spacing(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Layout_set_Spacing", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<std::tuple<double, double>> UI::Layout::cell_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "Layout_get_CellSize", _args));
}

inline ::krpc::Stream<UI::TextAnchor> UI::Layout::child_alignment_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::TextAnchor>(this->_connection, this->_connection.build_call("UI", "Layout_get_ChildAlignment", _args));
}

inline ::krpc::Stream<UI::GridConstraint> UI::Layout::constraint_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::GridConstraint>(this->_connection, this->_connection.build_call("UI", "Layout_get_Constraint", _args));
}

inline ::krpc::Stream<int32_t> UI::Layout::constraint_count_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("UI", "Layout_get_ConstraintCount", _args));
}

inline ::krpc::Stream<UI::Padding> UI::Layout::padding_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Padding>(this->_connection, this->_connection.build_call("UI", "Layout_get_Padding", _args));
}

inline ::krpc::Stream<float> UI::Layout::spacing_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("UI", "Layout_get_Spacing", _args));
}

inline ::krpc::schema::ProcedureCall UI::Layout::cell_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Layout_get_CellSize", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_cell_size_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Layout_set_CellSize", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::child_alignment_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Layout_get_ChildAlignment", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_child_alignment_call(UI::TextAnchor value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Layout_set_ChildAlignment", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::constraint_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Layout_get_Constraint", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_constraint_call(UI::GridConstraint value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Layout_set_Constraint", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::constraint_count_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Layout_get_ConstraintCount", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_constraint_count_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Layout_set_ConstraintCount", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::padding_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Layout_get_Padding", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_padding_call(UI::Padding value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Layout_set_Padding", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::spacing_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Layout_get_Spacing", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_spacing_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Layout_set_Spacing", _args);
}

inline ::krpc::schema::ProcedureCall UI::Layout::cell_size_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_get_CellSize");
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_cell_size_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_set_CellSize");
}

inline ::krpc::schema::ProcedureCall UI::Layout::child_alignment_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_get_ChildAlignment");
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_child_alignment_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_set_ChildAlignment");
}

inline ::krpc::schema::ProcedureCall UI::Layout::constraint_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_get_Constraint");
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_constraint_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_set_Constraint");
}

inline ::krpc::schema::ProcedureCall UI::Layout::constraint_count_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_get_ConstraintCount");
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_constraint_count_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_set_ConstraintCount");
}

inline ::krpc::schema::ProcedureCall UI::Layout::padding_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_get_Padding");
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_padding_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_set_Padding");
}

inline ::krpc::schema::ProcedureCall UI::Layout::spacing_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_get_Spacing");
}

inline ::krpc::schema::ProcedureCall UI::Layout::set_spacing_call_template() {
  return ::krpc::Connection::build_call("UI", "Layout_set_Spacing");
}

inline UI::LayoutElement::LayoutElement():
  RemoteObject("UI::LayoutElement") {}

inline UI::LayoutElement::LayoutElement(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::LayoutElement", id) {}

inline std::tuple<double, double> UI::LayoutElement::flexible_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "LayoutElement_get_FlexibleSize", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::LayoutElement::set_flexible_size(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "LayoutElement_set_FlexibleSize", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::LayoutElement::ignore_layout() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "LayoutElement_get_IgnoreLayout", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::LayoutElement::set_ignore_layout(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "LayoutElement_set_IgnoreLayout", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::LayoutElement::min_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "LayoutElement_get_MinSize", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::LayoutElement::set_min_size(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "LayoutElement_set_MinSize", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::LayoutElement::preferred_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "LayoutElement_get_PreferredSize", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::LayoutElement::set_preferred_size(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "LayoutElement_set_PreferredSize", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<std::tuple<double, double>> UI::LayoutElement::flexible_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "LayoutElement_get_FlexibleSize", _args));
}

inline ::krpc::Stream<bool> UI::LayoutElement::ignore_layout_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "LayoutElement_get_IgnoreLayout", _args));
}

inline ::krpc::Stream<std::tuple<double, double>> UI::LayoutElement::min_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "LayoutElement_get_MinSize", _args));
}

inline ::krpc::Stream<std::tuple<double, double>> UI::LayoutElement::preferred_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "LayoutElement_get_PreferredSize", _args));
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::flexible_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "LayoutElement_get_FlexibleSize", _args);
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::set_flexible_size_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "LayoutElement_set_FlexibleSize", _args);
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::ignore_layout_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "LayoutElement_get_IgnoreLayout", _args);
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::set_ignore_layout_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "LayoutElement_set_IgnoreLayout", _args);
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::min_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "LayoutElement_get_MinSize", _args);
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::set_min_size_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "LayoutElement_set_MinSize", _args);
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::preferred_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "LayoutElement_get_PreferredSize", _args);
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::set_preferred_size_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "LayoutElement_set_PreferredSize", _args);
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::flexible_size_call_template() {
  return ::krpc::Connection::build_call("UI", "LayoutElement_get_FlexibleSize");
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::set_flexible_size_call_template() {
  return ::krpc::Connection::build_call("UI", "LayoutElement_set_FlexibleSize");
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::ignore_layout_call_template() {
  return ::krpc::Connection::build_call("UI", "LayoutElement_get_IgnoreLayout");
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::set_ignore_layout_call_template() {
  return ::krpc::Connection::build_call("UI", "LayoutElement_set_IgnoreLayout");
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::min_size_call_template() {
  return ::krpc::Connection::build_call("UI", "LayoutElement_get_MinSize");
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::set_min_size_call_template() {
  return ::krpc::Connection::build_call("UI", "LayoutElement_set_MinSize");
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::preferred_size_call_template() {
  return ::krpc::Connection::build_call("UI", "LayoutElement_get_PreferredSize");
}

inline ::krpc::schema::ProcedureCall UI::LayoutElement::set_preferred_size_call_template() {
  return ::krpc::Connection::build_call("UI", "LayoutElement_set_PreferredSize");
}

inline UI::Panel::Panel():
  RemoteObject("UI::Panel") {}

inline UI::Panel::Panel(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Panel", id) {}

inline UI::Button UI::Panel::add_button(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddButton", _args, ::krpc::Connection::Returns::value);
  UI::Button _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Dropdown UI::Panel::add_dropdown(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddDropdown", _args, ::krpc::Connection::Returns::value);
  UI::Dropdown _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Layout UI::Panel::add_grid_layout() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_AddGridLayout", _args, ::krpc::Connection::Returns::value);
  UI::Layout _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Layout UI::Panel::add_horizontal_layout() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_AddHorizontalLayout", _args, ::krpc::Connection::Returns::value);
  UI::Layout _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Image UI::Panel::add_image(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddImage", _args, ::krpc::Connection::Returns::value);
  UI::Image _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::InputField UI::Panel::add_input_field(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddInputField", _args, ::krpc::Connection::Returns::value);
  UI::InputField _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Panel UI::Panel::add_panel(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddPanel", _args, ::krpc::Connection::Returns::value);
  UI::Panel _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::ScrollView UI::Panel::add_scroll_view(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddScrollView", _args, ::krpc::Connection::Returns::value);
  UI::ScrollView _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Slider UI::Panel::add_slider(bool vertical = false, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(vertical));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddSlider", _args, ::krpc::Connection::Returns::value);
  UI::Slider _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Text UI::Panel::add_text(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddText", _args, ::krpc::Connection::Returns::value);
  UI::Text _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Toggle UI::Panel::add_toggle(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("UI", "Panel_AddToggle", _args, ::krpc::Connection::Returns::value);
  UI::Toggle _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::ToggleGroup UI::Panel::add_toggle_group() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_AddToggleGroup", _args, ::krpc::Connection::Returns::value);
  UI::ToggleGroup _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Layout UI::Panel::add_vertical_layout() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_AddVerticalLayout", _args, ::krpc::Connection::Returns::value);
  UI::Layout _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Panel::bring_to_front() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Panel_BringToFront", _args, ::krpc::Connection::Returns::value);
}

inline void UI::Panel::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Panel_Remove", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGBA UI::Panel::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Panel::set_color(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Panel_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Panel::draggable() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_get_Draggable", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Panel::set_draggable(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Panel_set_Draggable", _args, ::krpc::Connection::Returns::value);
}

inline std::optional<UI::Layout> UI::Panel::layout() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_get_Layout", _args, ::krpc::Connection::Returns::value);
  std::optional<UI::Layout> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::LayoutElement UI::Panel::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::RectTransform UI::Panel::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::SizeFitter UI::Panel::size_fitter() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_get_SizeFitter", _args, ::krpc::Connection::Returns::value);
  UI::SizeFitter _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::PanelStyle UI::Panel::style() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_get_Style", _args, ::krpc::Connection::Returns::value);
  UI::PanelStyle _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Panel::set_style(UI::PanelStyle value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Panel_set_Style", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Panel::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Panel_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Panel::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Panel_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<UI::Button> UI::Panel::add_button_stream(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Button>(this->_connection, this->_connection.build_call("UI", "Panel_AddButton", _args));
}

inline ::krpc::Stream<UI::Dropdown> UI::Panel::add_dropdown_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Dropdown>(this->_connection, this->_connection.build_call("UI", "Panel_AddDropdown", _args));
}

inline ::krpc::Stream<UI::Layout> UI::Panel::add_grid_layout_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Layout>(this->_connection, this->_connection.build_call("UI", "Panel_AddGridLayout", _args));
}

inline ::krpc::Stream<UI::Layout> UI::Panel::add_horizontal_layout_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Layout>(this->_connection, this->_connection.build_call("UI", "Panel_AddHorizontalLayout", _args));
}

inline ::krpc::Stream<UI::Image> UI::Panel::add_image_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Image>(this->_connection, this->_connection.build_call("UI", "Panel_AddImage", _args));
}

inline ::krpc::Stream<UI::InputField> UI::Panel::add_input_field_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::InputField>(this->_connection, this->_connection.build_call("UI", "Panel_AddInputField", _args));
}

inline ::krpc::Stream<UI::Panel> UI::Panel::add_panel_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Panel>(this->_connection, this->_connection.build_call("UI", "Panel_AddPanel", _args));
}

inline ::krpc::Stream<UI::ScrollView> UI::Panel::add_scroll_view_stream(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::ScrollView>(this->_connection, this->_connection.build_call("UI", "Panel_AddScrollView", _args));
}

inline ::krpc::Stream<UI::Slider> UI::Panel::add_slider_stream(bool vertical = false, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(vertical));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Slider>(this->_connection, this->_connection.build_call("UI", "Panel_AddSlider", _args));
}

inline ::krpc::Stream<UI::Text> UI::Panel::add_text_stream(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Text>(this->_connection, this->_connection.build_call("UI", "Panel_AddText", _args));
}

inline ::krpc::Stream<UI::Toggle> UI::Panel::add_toggle_stream(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<UI::Toggle>(this->_connection, this->_connection.build_call("UI", "Panel_AddToggle", _args));
}

inline ::krpc::Stream<UI::ToggleGroup> UI::Panel::add_toggle_group_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::ToggleGroup>(this->_connection, this->_connection.build_call("UI", "Panel_AddToggleGroup", _args));
}

inline ::krpc::Stream<UI::Layout> UI::Panel::add_vertical_layout_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Layout>(this->_connection, this->_connection.build_call("UI", "Panel_AddVerticalLayout", _args));
}

inline ::krpc::Stream<void> UI::Panel::bring_to_front_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Panel_BringToFront", _args));
}

inline ::krpc::Stream<void> UI::Panel::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Panel_Remove", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> UI::Panel::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("UI", "Panel_get_Color", _args));
}

inline ::krpc::Stream<bool> UI::Panel::draggable_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Panel_get_Draggable", _args));
}

inline ::krpc::Stream<std::optional<UI::Layout>> UI::Panel::layout_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::optional<UI::Layout>>(this->_connection, this->_connection.build_call("UI", "Panel_get_Layout", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::Panel::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "Panel_get_LayoutElement", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::Panel::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "Panel_get_RectTransform", _args));
}

inline ::krpc::Stream<UI::SizeFitter> UI::Panel::size_fitter_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::SizeFitter>(this->_connection, this->_connection.build_call("UI", "Panel_get_SizeFitter", _args));
}

inline ::krpc::Stream<UI::PanelStyle> UI::Panel::style_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::PanelStyle>(this->_connection, this->_connection.build_call("UI", "Panel_get_Style", _args));
}

inline ::krpc::Stream<bool> UI::Panel::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Panel_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_button_call(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddButton", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_dropdown_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddDropdown", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_grid_layout_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_AddGridLayout", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_horizontal_layout_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_AddHorizontalLayout", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_image_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddImage", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_input_field_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddInputField", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_panel_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddPanel", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_scroll_view_call(bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddScrollView", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_slider_call(bool vertical = false, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(vertical));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddSlider", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_text_call(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddText", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_toggle_call(std::string content, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(content));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("UI", "Panel_AddToggle", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_toggle_group_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_AddToggleGroup", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_vertical_layout_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_AddVerticalLayout", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::bring_to_front_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_BringToFront", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::set_color_call(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Panel_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::draggable_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_get_Draggable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::set_draggable_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Panel_set_Draggable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::layout_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_get_Layout", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::size_fitter_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_get_SizeFitter", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::style_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_get_Style", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::set_style_call(UI::PanelStyle value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Panel_set_Style", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Panel_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Panel_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_button_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddButton");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_dropdown_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddDropdown");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_grid_layout_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddGridLayout");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_horizontal_layout_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddHorizontalLayout");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_image_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddImage");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_input_field_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddInputField");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_panel_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddPanel");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_scroll_view_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddScrollView");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_slider_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddSlider");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_text_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddText");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_toggle_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddToggle");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_toggle_group_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddToggleGroup");
}

inline ::krpc::schema::ProcedureCall UI::Panel::add_vertical_layout_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_AddVerticalLayout");
}

inline ::krpc::schema::ProcedureCall UI::Panel::bring_to_front_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_BringToFront");
}

inline ::krpc::schema::ProcedureCall UI::Panel::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_Remove");
}

inline ::krpc::schema::ProcedureCall UI::Panel::color_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_get_Color");
}

inline ::krpc::schema::ProcedureCall UI::Panel::set_color_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_set_Color");
}

inline ::krpc::schema::ProcedureCall UI::Panel::draggable_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_get_Draggable");
}

inline ::krpc::schema::ProcedureCall UI::Panel::set_draggable_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_set_Draggable");
}

inline ::krpc::schema::ProcedureCall UI::Panel::layout_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_get_Layout");
}

inline ::krpc::schema::ProcedureCall UI::Panel::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::Panel::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::Panel::size_fitter_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_get_SizeFitter");
}

inline ::krpc::schema::ProcedureCall UI::Panel::style_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_get_Style");
}

inline ::krpc::schema::ProcedureCall UI::Panel::set_style_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_set_Style");
}

inline ::krpc::schema::ProcedureCall UI::Panel::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Panel::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Panel_set_Visible");
}

inline UI::RectTransform::RectTransform():
  RemoteObject("UI::RectTransform") {}

inline UI::RectTransform::RectTransform(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::RectTransform", id) {}

inline void UI::RectTransform::set_anchor(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_Anchor", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::RectTransform::anchor_max() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_AnchorMax", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_anchor_max(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_AnchorMax", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::RectTransform::anchor_min() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_AnchorMin", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_anchor_min(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_AnchorMin", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> UI::RectTransform::local_position() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_LocalPosition", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_local_position(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_LocalPosition", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::RectTransform::lower_left() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_LowerLeft", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_lower_left(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_LowerLeft", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::RectTransform::pivot() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_Pivot", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_pivot(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_Pivot", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::RectTransform::position() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_Position", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_position(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_Position", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double, double> UI::RectTransform::rotation() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_Rotation", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_rotation(std::tuple<double, double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_Rotation", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> UI::RectTransform::scale() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_Scale", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_scale(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_Scale", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::RectTransform::size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_Size", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_size(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_Size", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double> UI::RectTransform::upper_right() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "RectTransform_get_UpperRight", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::RectTransform::set_upper_right(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "RectTransform_set_UpperRight", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<std::tuple<double, double>> UI::RectTransform::anchor_max_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_AnchorMax", _args));
}

inline ::krpc::Stream<std::tuple<double, double>> UI::RectTransform::anchor_min_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_AnchorMin", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> UI::RectTransform::local_position_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_LocalPosition", _args));
}

inline ::krpc::Stream<std::tuple<double, double>> UI::RectTransform::lower_left_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_LowerLeft", _args));
}

inline ::krpc::Stream<std::tuple<double, double>> UI::RectTransform::pivot_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_Pivot", _args));
}

inline ::krpc::Stream<std::tuple<double, double>> UI::RectTransform::position_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_Position", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> UI::RectTransform::rotation_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_Rotation", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> UI::RectTransform::scale_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_Scale", _args));
}

inline ::krpc::Stream<std::tuple<double, double>> UI::RectTransform::size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_Size", _args));
}

inline ::krpc::Stream<std::tuple<double, double>> UI::RectTransform::upper_right_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double>>(this->_connection, this->_connection.build_call("UI", "RectTransform_get_UpperRight", _args));
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_anchor_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_Anchor", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::anchor_max_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_AnchorMax", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_anchor_max_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_AnchorMax", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::anchor_min_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_AnchorMin", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_anchor_min_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_AnchorMin", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::local_position_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_LocalPosition", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_local_position_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_LocalPosition", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::lower_left_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_LowerLeft", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_lower_left_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_LowerLeft", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::pivot_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_Pivot", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_pivot_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_Pivot", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::position_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_Position", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_position_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_Position", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::rotation_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_Rotation", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_rotation_call(std::tuple<double, double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_Rotation", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::scale_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_Scale", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_scale_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_Scale", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_Size", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_size_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_Size", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::upper_right_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "RectTransform_get_UpperRight", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_upper_right_call(std::tuple<double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "RectTransform_set_UpperRight", _args);
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_anchor_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_Anchor");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::anchor_max_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_AnchorMax");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_anchor_max_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_AnchorMax");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::anchor_min_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_AnchorMin");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_anchor_min_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_AnchorMin");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::local_position_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_LocalPosition");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_local_position_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_LocalPosition");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::lower_left_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_LowerLeft");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_lower_left_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_LowerLeft");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::pivot_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_Pivot");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_pivot_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_Pivot");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::position_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_Position");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_position_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_Position");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::rotation_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_Rotation");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_rotation_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_Rotation");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::scale_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_Scale");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_scale_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_Scale");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::size_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_Size");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_size_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_Size");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::upper_right_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_get_UpperRight");
}

inline ::krpc::schema::ProcedureCall UI::RectTransform::set_upper_right_call_template() {
  return ::krpc::Connection::build_call("UI", "RectTransform_set_UpperRight");
}

inline UI::ScrollView::ScrollView():
  RemoteObject("UI::ScrollView") {}

inline UI::ScrollView::ScrollView(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::ScrollView", id) {}

inline void UI::ScrollView::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "ScrollView_Remove", _args, ::krpc::Connection::Returns::value);
}

inline UI::Panel UI::ScrollView::content() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ScrollView_get_Content", _args, ::krpc::Connection::Returns::value);
  UI::Panel _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool UI::ScrollView::horizontal() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ScrollView_get_Horizontal", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::ScrollView::set_horizontal(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "ScrollView_set_Horizontal", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::ScrollView::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ScrollView_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::RectTransform UI::ScrollView::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ScrollView_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool UI::ScrollView::vertical() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ScrollView_get_Vertical", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::ScrollView::set_vertical(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "ScrollView_set_Vertical", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::ScrollView::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ScrollView_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::ScrollView::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "ScrollView_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::ScrollView::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "ScrollView_Remove", _args));
}

inline ::krpc::Stream<UI::Panel> UI::ScrollView::content_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Panel>(this->_connection, this->_connection.build_call("UI", "ScrollView_get_Content", _args));
}

inline ::krpc::Stream<bool> UI::ScrollView::horizontal_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "ScrollView_get_Horizontal", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::ScrollView::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "ScrollView_get_LayoutElement", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::ScrollView::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "ScrollView_get_RectTransform", _args));
}

inline ::krpc::Stream<bool> UI::ScrollView::vertical_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "ScrollView_get_Vertical", _args));
}

inline ::krpc::Stream<bool> UI::ScrollView::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "ScrollView_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ScrollView_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::content_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ScrollView_get_Content", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::horizontal_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ScrollView_get_Horizontal", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::set_horizontal_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "ScrollView_set_Horizontal", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ScrollView_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ScrollView_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::vertical_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ScrollView_get_Vertical", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::set_vertical_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "ScrollView_set_Vertical", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ScrollView_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "ScrollView_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_Remove");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::content_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_get_Content");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::horizontal_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_get_Horizontal");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::set_horizontal_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_set_Horizontal");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::vertical_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_get_Vertical");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::set_vertical_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_set_Vertical");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::ScrollView::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "ScrollView_set_Visible");
}

inline UI::SizeFitter::SizeFitter():
  RemoteObject("UI::SizeFitter") {}

inline UI::SizeFitter::SizeFitter(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::SizeFitter", id) {}

inline UI::ContentSizeFit UI::SizeFitter::horizontal_fit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "SizeFitter_get_HorizontalFit", _args, ::krpc::Connection::Returns::value);
  UI::ContentSizeFit _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::SizeFitter::set_horizontal_fit(UI::ContentSizeFit value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "SizeFitter_set_HorizontalFit", _args, ::krpc::Connection::Returns::value);
}

inline UI::ContentSizeFit UI::SizeFitter::vertical_fit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "SizeFitter_get_VerticalFit", _args, ::krpc::Connection::Returns::value);
  UI::ContentSizeFit _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::SizeFitter::set_vertical_fit(UI::ContentSizeFit value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "SizeFitter_set_VerticalFit", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<UI::ContentSizeFit> UI::SizeFitter::horizontal_fit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::ContentSizeFit>(this->_connection, this->_connection.build_call("UI", "SizeFitter_get_HorizontalFit", _args));
}

inline ::krpc::Stream<UI::ContentSizeFit> UI::SizeFitter::vertical_fit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::ContentSizeFit>(this->_connection, this->_connection.build_call("UI", "SizeFitter_get_VerticalFit", _args));
}

inline ::krpc::schema::ProcedureCall UI::SizeFitter::horizontal_fit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "SizeFitter_get_HorizontalFit", _args);
}

inline ::krpc::schema::ProcedureCall UI::SizeFitter::set_horizontal_fit_call(UI::ContentSizeFit value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "SizeFitter_set_HorizontalFit", _args);
}

inline ::krpc::schema::ProcedureCall UI::SizeFitter::vertical_fit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "SizeFitter_get_VerticalFit", _args);
}

inline ::krpc::schema::ProcedureCall UI::SizeFitter::set_vertical_fit_call(UI::ContentSizeFit value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "SizeFitter_set_VerticalFit", _args);
}

inline ::krpc::schema::ProcedureCall UI::SizeFitter::horizontal_fit_call_template() {
  return ::krpc::Connection::build_call("UI", "SizeFitter_get_HorizontalFit");
}

inline ::krpc::schema::ProcedureCall UI::SizeFitter::set_horizontal_fit_call_template() {
  return ::krpc::Connection::build_call("UI", "SizeFitter_set_HorizontalFit");
}

inline ::krpc::schema::ProcedureCall UI::SizeFitter::vertical_fit_call_template() {
  return ::krpc::Connection::build_call("UI", "SizeFitter_get_VerticalFit");
}

inline ::krpc::schema::ProcedureCall UI::SizeFitter::set_vertical_fit_call_template() {
  return ::krpc::Connection::build_call("UI", "SizeFitter_set_VerticalFit");
}

inline UI::Slider::Slider():
  RemoteObject("UI::Slider") {}

inline UI::Slider::Slider(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Slider", id) {}

inline void UI::Slider::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Slider_Remove", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Slider::changed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_Changed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Slider::set_changed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Slider_set_Changed", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGBA UI::Slider::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Slider::set_color(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Slider_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Slider::interactable() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_Interactable", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Slider::set_interactable(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Slider_set_Interactable", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::Slider::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float UI::Slider::max() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_Max", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Slider::set_max(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Slider_set_Max", _args, ::krpc::Connection::Returns::value);
}

inline float UI::Slider::min() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_Min", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Slider::set_min(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Slider_set_Min", _args, ::krpc::Connection::Returns::value);
}

inline UI::RectTransform UI::Slider::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string UI::Slider::tooltip() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_Tooltip", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Slider::set_tooltip(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Slider_set_Tooltip", _args, ::krpc::Connection::Returns::value);
}

inline float UI::Slider::value() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_Value", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Slider::set_value(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Slider_set_Value", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Slider::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Slider_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Slider::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Slider_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::Slider::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Slider_Remove", _args));
}

inline ::krpc::Stream<bool> UI::Slider::changed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Slider_get_Changed", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> UI::Slider::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("UI", "Slider_get_Color", _args));
}

inline ::krpc::Stream<bool> UI::Slider::interactable_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Slider_get_Interactable", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::Slider::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "Slider_get_LayoutElement", _args));
}

inline ::krpc::Stream<float> UI::Slider::max_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("UI", "Slider_get_Max", _args));
}

inline ::krpc::Stream<float> UI::Slider::min_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("UI", "Slider_get_Min", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::Slider::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "Slider_get_RectTransform", _args));
}

inline ::krpc::Stream<std::string> UI::Slider::tooltip_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "Slider_get_Tooltip", _args));
}

inline ::krpc::Stream<float> UI::Slider::value_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("UI", "Slider_get_Value", _args));
}

inline ::krpc::Stream<bool> UI::Slider::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Slider_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::Slider::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::changed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_Changed", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_changed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Slider_set_Changed", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_color_call(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Slider_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::interactable_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_interactable_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Slider_set_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::max_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_Max", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_max_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Slider_set_Max", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::min_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_Min", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_min_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Slider_set_Min", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::tooltip_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_tooltip_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Slider_set_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::value_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_Value", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_value_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Slider_set_Value", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Slider_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Slider_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Slider::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_Remove");
}

inline ::krpc::schema::ProcedureCall UI::Slider::changed_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_Changed");
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_changed_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_set_Changed");
}

inline ::krpc::schema::ProcedureCall UI::Slider::color_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_Color");
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_color_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_set_Color");
}

inline ::krpc::schema::ProcedureCall UI::Slider::interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_set_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::Slider::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::Slider::max_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_Max");
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_max_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_set_Max");
}

inline ::krpc::schema::ProcedureCall UI::Slider::min_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_Min");
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_min_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_set_Min");
}

inline ::krpc::schema::ProcedureCall UI::Slider::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::Slider::tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_set_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::Slider::value_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_Value");
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_value_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_set_Value");
}

inline ::krpc::schema::ProcedureCall UI::Slider::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Slider::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Slider_set_Visible");
}

inline UI::Text::Text():
  RemoteObject("UI::Text") {}

inline UI::Text::Text(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Text", id) {}

inline void UI::Text::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Text_Remove", _args, ::krpc::Connection::Returns::value);
}

inline UI::TextAnchor UI::Text::alignment() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_Alignment", _args, ::krpc::Connection::Returns::value);
  UI::TextAnchor _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_alignment(UI::TextAnchor value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_Alignment", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<std::string> UI::Text::available_fonts() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_AvailableFonts", _args, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline StdLib::ColorRGBA UI::Text::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_color(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::string UI::Text::content() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_Content", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_content(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_Content", _args, ::krpc::Connection::Returns::value);
}

inline std::string UI::Text::font() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_Font", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_font(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_Font", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::Text::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float UI::Text::line_spacing() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_LineSpacing", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_line_spacing(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_LineSpacing", _args, ::krpc::Connection::Returns::value);
}

inline UI::RectTransform UI::Text::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t UI::Text::size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_Size", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_size(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_Size", _args, ::krpc::Connection::Returns::value);
}

inline UI::FontStyle UI::Text::style() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_Style", _args, ::krpc::Connection::Returns::value);
  UI::FontStyle _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_style(UI::FontStyle value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_Style", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Text::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Text::word_wrap() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Text_get_WordWrap", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Text::set_word_wrap(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Text_set_WordWrap", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::Text::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Text_Remove", _args));
}

inline ::krpc::Stream<UI::TextAnchor> UI::Text::alignment_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::TextAnchor>(this->_connection, this->_connection.build_call("UI", "Text_get_Alignment", _args));
}

inline ::krpc::Stream<std::vector<std::string>> UI::Text::available_fonts_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("UI", "Text_get_AvailableFonts", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> UI::Text::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("UI", "Text_get_Color", _args));
}

inline ::krpc::Stream<std::string> UI::Text::content_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "Text_get_Content", _args));
}

inline ::krpc::Stream<std::string> UI::Text::font_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "Text_get_Font", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::Text::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "Text_get_LayoutElement", _args));
}

inline ::krpc::Stream<float> UI::Text::line_spacing_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("UI", "Text_get_LineSpacing", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::Text::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "Text_get_RectTransform", _args));
}

inline ::krpc::Stream<int32_t> UI::Text::size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("UI", "Text_get_Size", _args));
}

inline ::krpc::Stream<UI::FontStyle> UI::Text::style_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::FontStyle>(this->_connection, this->_connection.build_call("UI", "Text_get_Style", _args));
}

inline ::krpc::Stream<bool> UI::Text::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Text_get_Visible", _args));
}

inline ::krpc::Stream<bool> UI::Text::word_wrap_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Text_get_WordWrap", _args));
}

inline ::krpc::schema::ProcedureCall UI::Text::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::alignment_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_Alignment", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_alignment_call(UI::TextAnchor value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_Alignment", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::available_fonts_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_AvailableFonts", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_color_call(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::content_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_Content", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_content_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_Content", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::font_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_Font", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_font_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_Font", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::line_spacing_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_LineSpacing", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_line_spacing_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_LineSpacing", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_Size", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_size_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_Size", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::style_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_Style", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_style_call(UI::FontStyle value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_Style", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::word_wrap_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Text_get_WordWrap", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::set_word_wrap_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Text_set_WordWrap", _args);
}

inline ::krpc::schema::ProcedureCall UI::Text::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_Remove");
}

inline ::krpc::schema::ProcedureCall UI::Text::alignment_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_Alignment");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_alignment_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_Alignment");
}

inline ::krpc::schema::ProcedureCall UI::Text::available_fonts_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_AvailableFonts");
}

inline ::krpc::schema::ProcedureCall UI::Text::color_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_Color");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_color_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_Color");
}

inline ::krpc::schema::ProcedureCall UI::Text::content_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_Content");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_content_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_Content");
}

inline ::krpc::schema::ProcedureCall UI::Text::font_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_Font");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_font_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_Font");
}

inline ::krpc::schema::ProcedureCall UI::Text::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::Text::line_spacing_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_LineSpacing");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_line_spacing_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_LineSpacing");
}

inline ::krpc::schema::ProcedureCall UI::Text::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::Text::size_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_Size");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_size_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_Size");
}

inline ::krpc::schema::ProcedureCall UI::Text::style_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_Style");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_style_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_Style");
}

inline ::krpc::schema::ProcedureCall UI::Text::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Text::word_wrap_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_get_WordWrap");
}

inline ::krpc::schema::ProcedureCall UI::Text::set_word_wrap_call_template() {
  return ::krpc::Connection::build_call("UI", "Text_set_WordWrap");
}

inline UI::Toggle::Toggle():
  RemoteObject("UI::Toggle") {}

inline UI::Toggle::Toggle(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::Toggle", id) {}

inline void UI::Toggle::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "Toggle_Remove", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Toggle::changed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_Changed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Toggle::set_changed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Toggle_set_Changed", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Toggle::checked() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_Checked", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Toggle::set_checked(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Toggle_set_Checked", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGBA UI::Toggle::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Toggle::set_color(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Toggle_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::optional<UI::ToggleGroup> UI::Toggle::group() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_Group", _args, ::krpc::Connection::Returns::value);
  std::optional<UI::ToggleGroup> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Toggle::set_group(std::optional<UI::ToggleGroup> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Toggle_set_Group", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Toggle::interactable() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_Interactable", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Toggle::set_interactable(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Toggle_set_Interactable", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::Toggle::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::RectTransform UI::Toggle::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::Text UI::Toggle::text() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_Text", _args, ::krpc::Connection::Returns::value);
  UI::Text _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string UI::Toggle::tooltip() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_Tooltip", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Toggle::set_tooltip(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Toggle_set_Tooltip", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::Toggle::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "Toggle_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::Toggle::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "Toggle_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::Toggle::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "Toggle_Remove", _args));
}

inline ::krpc::Stream<bool> UI::Toggle::changed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Toggle_get_Changed", _args));
}

inline ::krpc::Stream<bool> UI::Toggle::checked_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Toggle_get_Checked", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> UI::Toggle::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("UI", "Toggle_get_Color", _args));
}

inline ::krpc::Stream<std::optional<UI::ToggleGroup>> UI::Toggle::group_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::optional<UI::ToggleGroup>>(this->_connection, this->_connection.build_call("UI", "Toggle_get_Group", _args));
}

inline ::krpc::Stream<bool> UI::Toggle::interactable_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Toggle_get_Interactable", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::Toggle::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "Toggle_get_LayoutElement", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::Toggle::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "Toggle_get_RectTransform", _args));
}

inline ::krpc::Stream<UI::Text> UI::Toggle::text_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::Text>(this->_connection, this->_connection.build_call("UI", "Toggle_get_Text", _args));
}

inline ::krpc::Stream<std::string> UI::Toggle::tooltip_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("UI", "Toggle_get_Tooltip", _args));
}

inline ::krpc::Stream<bool> UI::Toggle::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "Toggle_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::Toggle::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::changed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_Changed", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_changed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Toggle_set_Changed", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::checked_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_Checked", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_checked_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Toggle_set_Checked", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_color_call(StdLib::ColorRGBA value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Toggle_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::group_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_Group", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_group_call(std::optional<UI::ToggleGroup> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Toggle_set_Group", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::interactable_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_interactable_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Toggle_set_Interactable", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::text_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_Text", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::tooltip_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_tooltip_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Toggle_set_Tooltip", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "Toggle_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "Toggle_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::Toggle::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_Remove");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::changed_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_Changed");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_changed_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_set_Changed");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::checked_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_Checked");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_checked_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_set_Checked");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::color_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_Color");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_color_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_set_Color");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::group_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_Group");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_group_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_set_Group");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_interactable_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_set_Interactable");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::text_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_Text");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_tooltip_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_set_Tooltip");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::Toggle::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "Toggle_set_Visible");
}

inline UI::ToggleGroup::ToggleGroup():
  RemoteObject("UI::ToggleGroup") {}

inline UI::ToggleGroup::ToggleGroup(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "UI::ToggleGroup", id) {}

inline void UI::ToggleGroup::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("UI", "ToggleGroup_Remove", _args, ::krpc::Connection::Returns::value);
}

inline bool UI::ToggleGroup::allow_switch_off() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ToggleGroup_get_AllowSwitchOff", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::ToggleGroup::set_allow_switch_off(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "ToggleGroup_set_AllowSwitchOff", _args, ::krpc::Connection::Returns::value);
}

inline UI::LayoutElement UI::ToggleGroup::layout_element() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ToggleGroup_get_LayoutElement", _args, ::krpc::Connection::Returns::value);
  UI::LayoutElement _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline UI::RectTransform UI::ToggleGroup::rect_transform() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ToggleGroup_get_RectTransform", _args, ::krpc::Connection::Returns::value);
  UI::RectTransform _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<UI::Toggle> UI::ToggleGroup::selected() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ToggleGroup_get_Selected", _args, ::krpc::Connection::Returns::value);
  std::optional<UI::Toggle> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool UI::ToggleGroup::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("UI", "ToggleGroup_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void UI::ToggleGroup::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("UI", "ToggleGroup_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> UI::ToggleGroup::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("UI", "ToggleGroup_Remove", _args));
}

inline ::krpc::Stream<bool> UI::ToggleGroup::allow_switch_off_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "ToggleGroup_get_AllowSwitchOff", _args));
}

inline ::krpc::Stream<UI::LayoutElement> UI::ToggleGroup::layout_element_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::LayoutElement>(this->_connection, this->_connection.build_call("UI", "ToggleGroup_get_LayoutElement", _args));
}

inline ::krpc::Stream<UI::RectTransform> UI::ToggleGroup::rect_transform_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::RectTransform>(this->_connection, this->_connection.build_call("UI", "ToggleGroup_get_RectTransform", _args));
}

inline ::krpc::Stream<std::optional<UI::Toggle>> UI::ToggleGroup::selected_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::optional<UI::Toggle>>(this->_connection, this->_connection.build_call("UI", "ToggleGroup_get_Selected", _args));
}

inline ::krpc::Stream<bool> UI::ToggleGroup::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("UI", "ToggleGroup_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ToggleGroup_Remove", _args);
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::allow_switch_off_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ToggleGroup_get_AllowSwitchOff", _args);
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::set_allow_switch_off_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "ToggleGroup_set_AllowSwitchOff", _args);
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::layout_element_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ToggleGroup_get_LayoutElement", _args);
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::rect_transform_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ToggleGroup_get_RectTransform", _args);
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::selected_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ToggleGroup_get_Selected", _args);
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("UI", "ToggleGroup_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("UI", "ToggleGroup_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::remove_call_template() {
  return ::krpc::Connection::build_call("UI", "ToggleGroup_Remove");
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::allow_switch_off_call_template() {
  return ::krpc::Connection::build_call("UI", "ToggleGroup_get_AllowSwitchOff");
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::set_allow_switch_off_call_template() {
  return ::krpc::Connection::build_call("UI", "ToggleGroup_set_AllowSwitchOff");
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::layout_element_call_template() {
  return ::krpc::Connection::build_call("UI", "ToggleGroup_get_LayoutElement");
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::rect_transform_call_template() {
  return ::krpc::Connection::build_call("UI", "ToggleGroup_get_RectTransform");
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::selected_call_template() {
  return ::krpc::Connection::build_call("UI", "ToggleGroup_get_Selected");
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::visible_call_template() {
  return ::krpc::Connection::build_call("UI", "ToggleGroup_get_Visible");
}

inline ::krpc::schema::ProcedureCall UI::ToggleGroup::set_visible_call_template() {
  return ::krpc::Connection::build_call("UI", "ToggleGroup_set_Visible");
}
}  // namespace services

}  // namespace krpc

// A structure is a type of this program's own, so unlike a tuple it can be given a std::hash,
// and an unordered container of one needs nothing further.
namespace std {

template <>
struct hash<krpc::services::UI::Padding> {
  std::size_t operator()(const krpc::services::UI::Padding& value) const {
    return krpc::hash_value(value);
  }
};

}  // namespace std

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
