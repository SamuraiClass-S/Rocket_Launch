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

#include <krpc/services/space_center.hpp>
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

class RasterPropMonitor : public ::krpc::RemoteService {
 public:
  explicit RasterPropMonitor(const ::krpc::Connection& connection);

  // Class forward declarations
  class Computer;
  class Display;
  class ExternalCamera;
  class Monitor;

  /**
   * The type of a Raster Prop Monitor variable. See krpc::services::RasterPropMonitor::Computer::variable_type().
   */
  enum struct VariableType {
    /**
     * A number. Access using krpc::services::RasterPropMonitor::Computer::number_variable().
     */
    number = 0,
    /**
     * A string. Access using krpc::services::RasterPropMonitor::Computer::string_variable().
     */
    string = 1
  };

  /**
   * The external cameras on a vessel's parts.
   * @param vessel The vessel.
   */
  std::vector<RasterPropMonitor::ExternalCamera> cameras(SpaceCenter::Vessel vessel);

  /**
   * The computer of a part.
   * Throws an exception if the part has no Raster Prop Monitor computer.
   * @param part The part.
   */
  RasterPropMonitor::Computer computer(SpaceCenter::Part part);

  /**
   * The computers of the parts of a vessel.
   * @param vessel The vessel.
   */
  std::vector<RasterPropMonitor::Computer> computers(SpaceCenter::Vessel vessel);

  /**
   * The display of a vessel with the given name, which every page whose
   * `KRPCDisplay` handler names it shows.
   * @param vessel The vessel.
   * @param name The name of the display.
   */
  RasterPropMonitor::Display display(SpaceCenter::Vessel vessel, std::string name);

  /**
   * The value of a persistent variable of a vessel, or `null` if it is not set.
   * Throws an exception if the vessel has no Raster Prop Monitor computer.
   * @param vessel The vessel.
   * @param name The name of the variable, without the `PERSISTENT_` prefix.
   */
  std::optional<double> global_persistent_variable(SpaceCenter::Vessel vessel, std::string name);

  /**
   * An event that fires when krpc::services::RasterPropMonitor::global_persistent_variable() changes.
   * The event lasts until it is removed.
   * Throws an exception if the vessel has no Raster Prop Monitor computer.
   * @param vessel The vessel.
   * @param name The name of the variable, without the `PERSISTENT_` prefix.
   */
  ::krpc::Event global_persistent_variable_changed(SpaceCenter::Vessel vessel, std::string name);

  /**
   * The monitors in the IVAs of a vessel's parts.
   * Throws an exception if the vessel is not the active vessel.
   * @param vessel The active vessel.
   *
   * KSP builds IVAs only for the active vessel.
   */
  std::vector<RasterPropMonitor::Monitor> monitors(SpaceCenter::Vessel vessel);

  /**
   * Remove a persistent variable of a vessel. The props that show it update.
   * Throws an exception if the vessel has no Raster Prop Monitor computer.
   * @param vessel The vessel.
   * @param name The name of the variable, without the `PERSISTENT_` prefix.
   */
  void remove_global_persistent_variable(SpaceCenter::Vessel vessel, std::string name);

  /**
   * Set a persistent variable of a vessel. The props that show it update.
   * Throws an exception if the vessel has no Raster Prop Monitor computer.
   * @param vessel The vessel.
   * @param name The name of the variable, without the `PERSISTENT_` prefix.
   * @param value The value.
   */
  void set_global_persistent_variable(SpaceCenter::Vessel vessel, std::string name, double value);

  /**
   * Whether Raster Prop Monitor is installed.
   */
  bool available();

  ::krpc::Stream<std::vector<RasterPropMonitor::ExternalCamera>> cameras_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<RasterPropMonitor::Computer> computer_stream(SpaceCenter::Part part);

  ::krpc::Stream<std::vector<RasterPropMonitor::Computer>> computers_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<RasterPropMonitor::Display> display_stream(SpaceCenter::Vessel vessel, std::string name);

  ::krpc::Stream<std::optional<double>> global_persistent_variable_stream(SpaceCenter::Vessel vessel, std::string name);

  ::krpc::Stream<::krpc::Event> global_persistent_variable_changed_stream(SpaceCenter::Vessel vessel, std::string name);

  ::krpc::Stream<std::vector<RasterPropMonitor::Monitor>> monitors_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<void> remove_global_persistent_variable_stream(SpaceCenter::Vessel vessel, std::string name);

  ::krpc::Stream<void> set_global_persistent_variable_stream(SpaceCenter::Vessel vessel, std::string name, double value);

  ::krpc::Stream<bool> available_stream();

  ::krpc::schema::ProcedureCall cameras_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall computer_call(SpaceCenter::Part part);

  ::krpc::schema::ProcedureCall computers_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall display_call(SpaceCenter::Vessel vessel, std::string name);

  ::krpc::schema::ProcedureCall global_persistent_variable_call(SpaceCenter::Vessel vessel, std::string name);

  ::krpc::schema::ProcedureCall global_persistent_variable_changed_call(SpaceCenter::Vessel vessel, std::string name);

  ::krpc::schema::ProcedureCall monitors_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall remove_global_persistent_variable_call(SpaceCenter::Vessel vessel, std::string name);

  ::krpc::schema::ProcedureCall set_global_persistent_variable_call(SpaceCenter::Vessel vessel, std::string name, double value);

  ::krpc::schema::ProcedureCall available_call();

  static ::krpc::schema::ProcedureCall cameras_call_template();

  static ::krpc::schema::ProcedureCall computer_call_template();

  static ::krpc::schema::ProcedureCall computers_call_template();

  static ::krpc::schema::ProcedureCall display_call_template();

  static ::krpc::schema::ProcedureCall global_persistent_variable_call_template();

  static ::krpc::schema::ProcedureCall global_persistent_variable_changed_call_template();

  static ::krpc::schema::ProcedureCall monitors_call_template();

  static ::krpc::schema::ProcedureCall remove_global_persistent_variable_call_template();

  static ::krpc::schema::ProcedureCall set_global_persistent_variable_call_template();

  static ::krpc::schema::ProcedureCall available_call_template();

  /**
   * The Raster Prop Monitor computer of a part, which holds the variables its props show.
   * Obtained by calling krpc::services::RasterPropMonitor::computer() or
   * krpc::services::RasterPropMonitor::computers().
   */
  class Computer : public ::krpc::RemoteObject<Computer> {
   public:
    Computer();
    Computer(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Text with its variables formatted as a monitor page formats them, e.g.
     * `{0:SIP6.1}m $&$ ALTITUDE`. Each line takes its own variables.
     * Throws an exception if Raster Prop Monitor does not recognize a variable, or a
     * format is invalid.
     * @param text The text, in the format of a monitor page.
     */
    std::string format_variables(std::string text);

    /**
     * The value of a number variable. Raster Prop Monitor gives a boolean as 0 or 1.
     * Throws an exception if Raster Prop Monitor does not recognize the variable, or
     * its value is a string.
     * @param name The name of the variable, e.g. `ALTITUDE`.
     */
    double number_variable(std::string name);

    /**
     * The value of a persistent variable of the part, or else of the vessel, or
     * `null` if neither is set. Props read it as `PERSISTENT_name`.
     * @param name The name of the variable, without the `PERSISTENT_` prefix.
     */
    std::optional<double> persistent_variable(std::string name);

    /**
     * An event that fires when krpc::services::RasterPropMonitor::Computer::persistent_variable() changes, such as when a
     * switch in the IVA sets it. The event lasts until it is removed.
     * @param name The name of the variable, without the `PERSISTENT_` prefix.
     */
    ::krpc::Event persistent_variable_changed(std::string name);

    /**
     * Remove a persistent variable of the part. The props that show it update.
     * @param name The name of the variable, without the `PERSISTENT_` prefix.
     */
    void remove_persistent_variable(std::string name);

    /**
     * Set a persistent variable of the part. The props that show it update.
     * @param name The name of the variable, without the `PERSISTENT_` prefix.
     * @param value The value.
     */
    void set_persistent_variable(std::string name, double value);

    /**
     * The value of a variable as a string. A number gives its invariant culture string.
     * Throws an exception if Raster Prop Monitor does not recognize the variable.
     * @param name The name of the variable, e.g. `ALTITUDE`.
     */
    std::string string_variable(std::string name);

    /**
     * The type of a variable's current value.
     * Throws an exception if Raster Prop Monitor does not recognize the variable.
     * @param name The name of the variable, e.g. `ALTITUDE`.
     */
    RasterPropMonitor::VariableType variable_type(std::string name);

    /**
     * The part the computer is on.
     */
    SpaceCenter::Part part();

    ::krpc::Stream<std::string> format_variables_stream(std::string text);

    ::krpc::Stream<double> number_variable_stream(std::string name);

    ::krpc::Stream<std::optional<double>> persistent_variable_stream(std::string name);

    ::krpc::Stream<::krpc::Event> persistent_variable_changed_stream(std::string name);

    ::krpc::Stream<void> remove_persistent_variable_stream(std::string name);

    ::krpc::Stream<void> set_persistent_variable_stream(std::string name, double value);

    ::krpc::Stream<std::string> string_variable_stream(std::string name);

    ::krpc::Stream<RasterPropMonitor::VariableType> variable_type_stream(std::string name);

    ::krpc::Stream<SpaceCenter::Part> part_stream();

    ::krpc::schema::ProcedureCall format_variables_call(std::string text);

    ::krpc::schema::ProcedureCall number_variable_call(std::string name);

    ::krpc::schema::ProcedureCall persistent_variable_call(std::string name);

    ::krpc::schema::ProcedureCall persistent_variable_changed_call(std::string name);

    ::krpc::schema::ProcedureCall remove_persistent_variable_call(std::string name);

    ::krpc::schema::ProcedureCall set_persistent_variable_call(std::string name, double value);

    ::krpc::schema::ProcedureCall string_variable_call(std::string name);

    ::krpc::schema::ProcedureCall variable_type_call(std::string name);

    ::krpc::schema::ProcedureCall part_call();

    static ::krpc::schema::ProcedureCall format_variables_call_template();

    static ::krpc::schema::ProcedureCall number_variable_call_template();

    static ::krpc::schema::ProcedureCall persistent_variable_call_template();

    static ::krpc::schema::ProcedureCall persistent_variable_changed_call_template();

    static ::krpc::schema::ProcedureCall remove_persistent_variable_call_template();

    static ::krpc::schema::ProcedureCall set_persistent_variable_call_template();

    static ::krpc::schema::ProcedureCall string_variable_call_template();

    static ::krpc::schema::ProcedureCall variable_type_call_template();

    static ::krpc::schema::ProcedureCall part_call_template();
  };

  /**
   * A screen page that a script draws, and whose button presses it answers. Obtained by
   * calling krpc::services::RasterPropMonitor::Monitor::display() or krpc::services::RasterPropMonitor::display().
   *
   * A monitor shows a display on a page whose handler is `KRPCDisplay`. kRPC's
   * optional Module Manager patch adds such a page, named `krpc`, to every monitor.
   * The content is kept while KSP builds the IVA again, but not saved with the game.
   */
  class Display : public ::krpc::RemoteObject<Display> {
   public:
    Display();
    Display(const ::krpc::Connection& connection, uint64_t id);

    /**
     * An event that fires when a monitor showing the display has a button pressed.
     * The event lasts until it is removed.
     * @param id The button's index in krpc::services::RasterPropMonitor::Monitor::buttons().
     */
    ::krpc::Event button_pressed(int32_t id);

    /**
     * An event that fires when a monitor showing the display has a button released.
     * The event lasts until it is removed.
     * @param id The button's index in krpc::services::RasterPropMonitor::Monitor::buttons().
     */
    ::krpc::Event button_released(int32_t id);

    /**
     * Clear the text and the image.
     */
    void clear();

    /**
     * The background image of the display, drawn under the text and scaled to the
     * screen, as a PNG or JPEG image. `null` for none.
     * Throws an exception if the image does not decode.
     */
    std::optional<std::string> image();

    /**
     * The background image of the display, drawn under the text and scaled to the
     * screen, as a PNG or JPEG image. `null` for none.
     * Throws an exception if the image does not decode.
     */
    void set_image(std::optional<std::string> value);

    /**
     * The name of the display, or `null` for a monitor's own display.
     */
    std::optional<std::string> name();

    /**
     * Whether a monitor shows the display now.
     */
    bool shown();

    /**
     * The text of the display, in Raster Prop Monitor's page format. It can hold
     * markup, such as `[#ff0000]` for a color, and a line can format variables, as
     * in `{0:F0} m $&$ ALTITUDE`. Raster Prop Monitor updates the variables as
     * it draws.
     */
    std::string text();

    /**
     * The text of the display, in Raster Prop Monitor's page format. It can hold
     * markup, such as `[#ff0000]` for a color, and a line can format variables, as
     * in `{0:F0} m $&$ ALTITUDE`. Raster Prop Monitor updates the variables as
     * it draws.
     */
    void set_text(std::string value);

    ::krpc::Stream<::krpc::Event> button_pressed_stream(int32_t id);

    ::krpc::Stream<::krpc::Event> button_released_stream(int32_t id);

    ::krpc::Stream<void> clear_stream();

    ::krpc::Stream<std::optional<std::string>> image_stream();

    ::krpc::Stream<std::optional<std::string>> name_stream();

    ::krpc::Stream<bool> shown_stream();

    ::krpc::Stream<std::string> text_stream();

    ::krpc::schema::ProcedureCall button_pressed_call(int32_t id);

    ::krpc::schema::ProcedureCall button_released_call(int32_t id);

    ::krpc::schema::ProcedureCall clear_call();

    ::krpc::schema::ProcedureCall image_call();

    ::krpc::schema::ProcedureCall set_image_call(std::optional<std::string> value);

    ::krpc::schema::ProcedureCall name_call();

    ::krpc::schema::ProcedureCall shown_call();

    ::krpc::schema::ProcedureCall text_call();

    ::krpc::schema::ProcedureCall set_text_call(std::string value);

    static ::krpc::schema::ProcedureCall button_pressed_call_template();

    static ::krpc::schema::ProcedureCall button_released_call_template();

    static ::krpc::schema::ProcedureCall clear_call_template();

    static ::krpc::schema::ProcedureCall image_call_template();

    static ::krpc::schema::ProcedureCall set_image_call_template();

    static ::krpc::schema::ProcedureCall name_call_template();

    static ::krpc::schema::ProcedureCall shown_call_template();

    static ::krpc::schema::ProcedureCall text_call_template();

    static ::krpc::schema::ProcedureCall set_text_call_template();
  };

  /**
   * A Raster Prop Monitor external camera: a part that the MFD camera pages show, such as
   * the JSI External Radial-mount Camera. Obtained by calling
   * krpc::services::RasterPropMonitor::cameras().
   */
  class ExternalCamera : public ::krpc::RemoteObject<ExternalCamera> {
   public:
    ExternalCamera();
    ExternalCamera(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The camera's view as an image, rendered now. Streamed at a rate, it is a video of
     * the camera, for which JPEG is smaller and faster.
     * Throws an exception if the camera is not on the active vessel.
     * @param width The width of the image, in pixels.
     * @param height The height of the image, in pixels.
     * @param format The format of the image.
     * @param quality The quality of a JPEG image, from 1 to 100.
     * @return The image data.
     */
    std::string image(int32_t width, int32_t height, StdLib::ImageFormat format, int32_t quality);

    /**
     * The field of view that krpc::services::RasterPropMonitor::ExternalCamera::image() renders at, in degrees. It starts at
     * krpc::services::RasterPropMonitor::ExternalCamera::max_fov(), as on an MFD camera page, and a value set is clamped
     * to the camera's range.
     */
    float fov();

    /**
     * The field of view that krpc::services::RasterPropMonitor::ExternalCamera::image() renders at, in degrees. It starts at
     * krpc::services::RasterPropMonitor::ExternalCamera::max_fov(), as on an MFD camera page, and a value set is clamped
     * to the camera's range.
     */
    void set_fov(float value);

    /**
     * The largest field of view of the camera, in degrees.
     */
    float max_fov();

    /**
     * The smallest field of view of the camera, in degrees.
     */
    float min_fov();

    /**
     * The camera's identifier, e.g. `ExtCam1`, which the MFD camera pages select it
     * by. The player sets the number in the part's menu.
     */
    std::string name();

    /**
     * The part the camera is on.
     */
    SpaceCenter::Part part();

    ::krpc::Stream<std::string> image_stream(int32_t width, int32_t height, StdLib::ImageFormat format, int32_t quality);

    ::krpc::Stream<float> fov_stream();

    ::krpc::Stream<float> max_fov_stream();

    ::krpc::Stream<float> min_fov_stream();

    ::krpc::Stream<std::string> name_stream();

    ::krpc::Stream<SpaceCenter::Part> part_stream();

    ::krpc::schema::ProcedureCall image_call(int32_t width, int32_t height, StdLib::ImageFormat format, int32_t quality);

    ::krpc::schema::ProcedureCall fov_call();

    ::krpc::schema::ProcedureCall set_fov_call(float value);

    ::krpc::schema::ProcedureCall max_fov_call();

    ::krpc::schema::ProcedureCall min_fov_call();

    ::krpc::schema::ProcedureCall name_call();

    ::krpc::schema::ProcedureCall part_call();

    static ::krpc::schema::ProcedureCall image_call_template();

    static ::krpc::schema::ProcedureCall fov_call_template();

    static ::krpc::schema::ProcedureCall set_fov_call_template();

    static ::krpc::schema::ProcedureCall max_fov_call_template();

    static ::krpc::schema::ProcedureCall min_fov_call_template();

    static ::krpc::schema::ProcedureCall name_call_template();

    static ::krpc::schema::ProcedureCall part_call_template();
  };

  /**
   * A Raster Prop Monitor screen in an IVA, such as an MFD.
   * Obtained by calling krpc::services::RasterPropMonitor::monitors().
   *
   * Raster Prop Monitor draws a monitor only while the player is in the IVA of its pod, or
   * the IVA overlay is on. Reading another monitor's text or image updates it, in any camera
   * mode.
   */
  class Monitor : public ::krpc::RemoteObject<Monitor> {
   public:
    Monitor();
    Monitor(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Take a page button from Raster Prop Monitor. A press of the button then shows the
     * given page, such as the `krpc` page of the monitor's own display, in place of
     * the pages Raster Prop Monitor assigns it, and fires krpc::services::RasterPropMonitor::Monitor::captured_button_pressed().
     * The capture lasts while KSP builds the IVA again, but is not saved with the game.
     * Throws an exception if the button does not select the monitor's pages, or the
     * monitor has no page with the name.
     * @param name The name of the button, from krpc::services::RasterPropMonitor::Monitor::page_buttons().
     * @param page The name of the page to show.
     */
    void capture_button(std::string name, std::string page);

    /**
     * An event that fires when the player presses a captured page button.
     * The event lasts until it is removed.
     * @param name The name of the button.
     */
    ::krpc::Event captured_button_pressed(std::string name);

    /**
     * The screen as an image, at krpc::services::RasterPropMonitor::Monitor::screen_pixel_width() by
     * krpc::services::RasterPropMonitor::Monitor::screen_pixel_height() pixels.
     * @param format The format of the image.
     * @param quality The quality of a JPEG image, from 1 to 100.
     * @return The image data.
     */
    std::string image(StdLib::ImageFormat format, int32_t quality);

    /**
     * Press and release a button, as the player does. The release is on the next frame.
     * Throws an exception if the monitor has no button with the identifier.
     * @param id The button's index in krpc::services::RasterPropMonitor::Monitor::buttons().
     */
    void press_button(int32_t id);

    /**
     * Press and release a page button, as the player does. The release is on the next
     * frame. A captured button shows the page the script chose.
     * Throws an exception if the button does not select the monitor's pages.
     * @param name The name of the button, from krpc::services::RasterPropMonitor::Monitor::page_buttons().
     */
    void press_page_button(std::string name);

    /**
     * Give a captured page button back to Raster Prop Monitor.
     * @param name The name of the button.
     */
    void release_capture(std::string name);

    /**
     * Returns the name of the page the monitor shows, and sets it as a press of the page's
     * button does. Raster Prop Monitor can refuse the switch, or redirect it to another
     * page, as the prop's configuration sets. Throws an exception if the monitor has no page with
     * the name.
     */
    std::string active_page();

    /**
     * Returns the name of the page the monitor shows, and sets it as a press of the page's
     * button does. Raster Prop Monitor can refuse the switch, or redirect it to another
     * page, as the prop's configuration sets. Throws an exception if the monitor has no page with
     * the name.
     */
    void set_active_page(std::string value);

    /**
     * The names of the monitor's buttons, e.g. `button_UP`. A button's index in
     * this list is its identifier. A name is empty where the configuration leaves a gap.
     *
     * These are the buttons that the active page handles. The buttons that select pages
     * are not in the list.
     */
    std::vector<std::string> buttons();

    /**
     * The color of text with no color tag, on the active page.
     */
    StdLib::ColorRGBA default_color();

    /**
     * The monitor's own display, which its pages show when their `KRPCDisplay`
     * handler names no display.
     */
    RasterPropMonitor::Display display();

    /**
     * The height of a character, in pixels.
     */
    int32_t letter_height();

    /**
     * The width of a character, in pixels.
     */
    int32_t letter_width();

    /**
     * The names of the prop's buttons that select the monitor's pages, e.g.
     * `buttonR1`. A captured button is one of them.
     */
    std::vector<std::string> page_buttons();

    /**
     * The names of the pages, in the order of the prop's configuration.
     */
    std::vector<std::string> pages();

    /**
     * The part the monitor is in.
     */
    SpaceCenter::Part part();

    /**
     * The name of the prop, e.g. `RasterPropMonitorBasicMFD`.
     */
    std::string prop_name();

    /**
     * The text of the active page with its variables formatted, and Raster Prop
     * Monitor's markup kept: colors `[#rrggbb]` and `[#rrggbbaa]`, nudges
     * `[@xN]` and `[@yN]` in pixels, `[hw]` and `[dw]` for half and
     * double width, `[sup]`, `[sub]` and `[fontN]`.
     *
     * The page's text overlay, drawn over the text, is not included.
     */
    std::string raw_text();

    /**
     * The height of the screen, in lines.
     */
    int32_t screen_height();

    /**
     * The height of the screen, in pixels.
     */
    int32_t screen_pixel_height();

    /**
     * The width of the screen, in pixels.
     */
    int32_t screen_pixel_width();

    /**
     * The width of the screen, in characters.
     */
    int32_t screen_width();

    /**
     * The text of the active page, as the screen shows it: one line per screen line,
     * holding the characters Raster Prop Monitor draws. The tags it draws nothing for,
     * such as colors, are removed.
     */
    std::string text();

    /**
     * The names of the variables the active page shows, in the order of its text.
     */
    std::vector<std::string> variables();

    ::krpc::Stream<void> capture_button_stream(std::string name, std::string page);

    ::krpc::Stream<::krpc::Event> captured_button_pressed_stream(std::string name);

    ::krpc::Stream<std::string> image_stream(StdLib::ImageFormat format, int32_t quality);

    ::krpc::Stream<void> press_button_stream(int32_t id);

    ::krpc::Stream<void> press_page_button_stream(std::string name);

    ::krpc::Stream<void> release_capture_stream(std::string name);

    ::krpc::Stream<std::string> active_page_stream();

    ::krpc::Stream<std::vector<std::string>> buttons_stream();

    ::krpc::Stream<StdLib::ColorRGBA> default_color_stream();

    ::krpc::Stream<RasterPropMonitor::Display> display_stream();

    ::krpc::Stream<int32_t> letter_height_stream();

    ::krpc::Stream<int32_t> letter_width_stream();

    ::krpc::Stream<std::vector<std::string>> page_buttons_stream();

    ::krpc::Stream<std::vector<std::string>> pages_stream();

    ::krpc::Stream<SpaceCenter::Part> part_stream();

    ::krpc::Stream<std::string> prop_name_stream();

    ::krpc::Stream<std::string> raw_text_stream();

    ::krpc::Stream<int32_t> screen_height_stream();

    ::krpc::Stream<int32_t> screen_pixel_height_stream();

    ::krpc::Stream<int32_t> screen_pixel_width_stream();

    ::krpc::Stream<int32_t> screen_width_stream();

    ::krpc::Stream<std::string> text_stream();

    ::krpc::Stream<std::vector<std::string>> variables_stream();

    ::krpc::schema::ProcedureCall capture_button_call(std::string name, std::string page);

    ::krpc::schema::ProcedureCall captured_button_pressed_call(std::string name);

    ::krpc::schema::ProcedureCall image_call(StdLib::ImageFormat format, int32_t quality);

    ::krpc::schema::ProcedureCall press_button_call(int32_t id);

    ::krpc::schema::ProcedureCall press_page_button_call(std::string name);

    ::krpc::schema::ProcedureCall release_capture_call(std::string name);

    ::krpc::schema::ProcedureCall active_page_call();

    ::krpc::schema::ProcedureCall set_active_page_call(std::string value);

    ::krpc::schema::ProcedureCall buttons_call();

    ::krpc::schema::ProcedureCall default_color_call();

    ::krpc::schema::ProcedureCall display_call();

    ::krpc::schema::ProcedureCall letter_height_call();

    ::krpc::schema::ProcedureCall letter_width_call();

    ::krpc::schema::ProcedureCall page_buttons_call();

    ::krpc::schema::ProcedureCall pages_call();

    ::krpc::schema::ProcedureCall part_call();

    ::krpc::schema::ProcedureCall prop_name_call();

    ::krpc::schema::ProcedureCall raw_text_call();

    ::krpc::schema::ProcedureCall screen_height_call();

    ::krpc::schema::ProcedureCall screen_pixel_height_call();

    ::krpc::schema::ProcedureCall screen_pixel_width_call();

    ::krpc::schema::ProcedureCall screen_width_call();

    ::krpc::schema::ProcedureCall text_call();

    ::krpc::schema::ProcedureCall variables_call();

    static ::krpc::schema::ProcedureCall capture_button_call_template();

    static ::krpc::schema::ProcedureCall captured_button_pressed_call_template();

    static ::krpc::schema::ProcedureCall image_call_template();

    static ::krpc::schema::ProcedureCall press_button_call_template();

    static ::krpc::schema::ProcedureCall press_page_button_call_template();

    static ::krpc::schema::ProcedureCall release_capture_call_template();

    static ::krpc::schema::ProcedureCall active_page_call_template();

    static ::krpc::schema::ProcedureCall set_active_page_call_template();

    static ::krpc::schema::ProcedureCall buttons_call_template();

    static ::krpc::schema::ProcedureCall default_color_call_template();

    static ::krpc::schema::ProcedureCall display_call_template();

    static ::krpc::schema::ProcedureCall letter_height_call_template();

    static ::krpc::schema::ProcedureCall letter_width_call_template();

    static ::krpc::schema::ProcedureCall page_buttons_call_template();

    static ::krpc::schema::ProcedureCall pages_call_template();

    static ::krpc::schema::ProcedureCall part_call_template();

    static ::krpc::schema::ProcedureCall prop_name_call_template();

    static ::krpc::schema::ProcedureCall raw_text_call_template();

    static ::krpc::schema::ProcedureCall screen_height_call_template();

    static ::krpc::schema::ProcedureCall screen_pixel_height_call_template();

    static ::krpc::schema::ProcedureCall screen_pixel_width_call_template();

    static ::krpc::schema::ProcedureCall screen_width_call_template();

    static ::krpc::schema::ProcedureCall text_call_template();

    static ::krpc::schema::ProcedureCall variables_call_template();
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::RasterPropMonitor::VariableType& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::RasterPropMonitor::VariableType& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::RasterPropMonitor::VariableType>(x);
  }

}  // namespace decoder
// A collection encoder or decoder calls encode and decode on the type it contains
// without qualifying them. The ones above are declared after those templates, so
// argument dependent lookup is what reaches them. It searches the namespace that
// encloses the type, which is this one. These name the same functions here, as a
// second function with the same signature is ambiguous to a compiler that finds both.
namespace services {
  using krpc::encoder::encode;
  using krpc::decoder::decode;
}  // namespace services

namespace services {

inline RasterPropMonitor::RasterPropMonitor(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline std::vector<RasterPropMonitor::ExternalCamera> RasterPropMonitor::cameras(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Cameras", _args, ::krpc::Connection::Returns::value);
  std::vector<RasterPropMonitor::ExternalCamera> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline RasterPropMonitor::Computer RasterPropMonitor::computer(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computer", _args, ::krpc::Connection::Returns::value);
  RasterPropMonitor::Computer _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<RasterPropMonitor::Computer> RasterPropMonitor::computers(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computers", _args, ::krpc::Connection::Returns::value);
  std::vector<RasterPropMonitor::Computer> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline RasterPropMonitor::Display RasterPropMonitor::display(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Display", _args, ::krpc::Connection::Returns::value);
  RasterPropMonitor::Display _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<double> RasterPropMonitor::global_persistent_variable(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "GlobalPersistentVariable", _args, ::krpc::Connection::Returns::value);
  std::optional<double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Event RasterPropMonitor::global_persistent_variable_changed(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "GlobalPersistentVariableChanged", _args, ::krpc::Connection::Returns::stream);
  ::krpc::Event _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<RasterPropMonitor::Monitor> RasterPropMonitor::monitors(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitors", _args, ::krpc::Connection::Returns::value);
  std::vector<RasterPropMonitor::Monitor> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RasterPropMonitor::remove_global_persistent_variable(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  this->_connection.invoke("RasterPropMonitor", "RemoveGlobalPersistentVariable", _args, ::krpc::Connection::Returns::value);
}

inline void RasterPropMonitor::set_global_persistent_variable(SpaceCenter::Vessel vessel, std::string name, double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RasterPropMonitor", "SetGlobalPersistentVariable", _args, ::krpc::Connection::Returns::value);
}

inline bool RasterPropMonitor::available() {
  auto _data = this->_connection.invoke("RasterPropMonitor", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<RasterPropMonitor::ExternalCamera>> RasterPropMonitor::cameras_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<std::vector<RasterPropMonitor::ExternalCamera>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Cameras", _args));
}

inline ::krpc::Stream<RasterPropMonitor::Computer> RasterPropMonitor::computer_stream(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return ::krpc::Stream<RasterPropMonitor::Computer>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer", _args));
}

inline ::krpc::Stream<std::vector<RasterPropMonitor::Computer>> RasterPropMonitor::computers_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<std::vector<RasterPropMonitor::Computer>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computers", _args));
}

inline ::krpc::Stream<RasterPropMonitor::Display> RasterPropMonitor::display_stream(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<RasterPropMonitor::Display>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Display", _args));
}

inline ::krpc::Stream<std::optional<double>> RasterPropMonitor::global_persistent_variable_stream(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<std::optional<double>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "GlobalPersistentVariable", _args));
}

inline ::krpc::Stream<::krpc::Event> RasterPropMonitor::global_persistent_variable_changed_stream(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<::krpc::Event>(this->_connection, this->_connection.build_call("RasterPropMonitor", "GlobalPersistentVariableChanged", _args));
}

inline ::krpc::Stream<std::vector<RasterPropMonitor::Monitor>> RasterPropMonitor::monitors_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<std::vector<RasterPropMonitor::Monitor>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitors", _args));
}

inline ::krpc::Stream<void> RasterPropMonitor::remove_global_persistent_variable_stream(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "RemoveGlobalPersistentVariable", _args));
}

inline ::krpc::Stream<void> RasterPropMonitor::set_global_persistent_variable_stream(SpaceCenter::Vessel vessel, std::string name, double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(value));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "SetGlobalPersistentVariable", _args));
}

inline ::krpc::Stream<bool> RasterPropMonitor::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("RasterPropMonitor", "get_Available"));
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::cameras_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("RasterPropMonitor", "Cameras", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::computer_call(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return this->_connection.build_call("RasterPropMonitor", "Computer", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::computers_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("RasterPropMonitor", "Computers", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::display_call(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Display", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::global_persistent_variable_call(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "GlobalPersistentVariable", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::global_persistent_variable_changed_call(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "GlobalPersistentVariableChanged", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::monitors_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("RasterPropMonitor", "Monitors", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::remove_global_persistent_variable_call(SpaceCenter::Vessel vessel, std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "RemoveGlobalPersistentVariable", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::set_global_persistent_variable_call(SpaceCenter::Vessel vessel, std::string name, double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RasterPropMonitor", "SetGlobalPersistentVariable", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::available_call() {
  return this->_connection.build_call("RasterPropMonitor", "get_Available");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::cameras_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Cameras");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::computer_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::computers_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computers");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::display_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::global_persistent_variable_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "GlobalPersistentVariable");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::global_persistent_variable_changed_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "GlobalPersistentVariableChanged");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::monitors_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitors");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::remove_global_persistent_variable_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "RemoveGlobalPersistentVariable");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::set_global_persistent_variable_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "SetGlobalPersistentVariable");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::available_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "get_Available");
}

inline RasterPropMonitor::Computer::Computer():
  RemoteObject("RasterPropMonitor::Computer") {}

inline RasterPropMonitor::Computer::Computer(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "RasterPropMonitor::Computer", id) {}

inline std::string RasterPropMonitor::Computer::format_variables(std::string text) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(text));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computer_FormatVariables", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double RasterPropMonitor::Computer::number_variable(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computer_NumberVariable", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<double> RasterPropMonitor::Computer::persistent_variable(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computer_PersistentVariable", _args, ::krpc::Connection::Returns::value);
  std::optional<double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Event RasterPropMonitor::Computer::persistent_variable_changed(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computer_PersistentVariableChanged", _args, ::krpc::Connection::Returns::stream);
  ::krpc::Event _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RasterPropMonitor::Computer::remove_persistent_variable(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  this->_connection.invoke("RasterPropMonitor", "Computer_RemovePersistentVariable", _args, ::krpc::Connection::Returns::value);
}

inline void RasterPropMonitor::Computer::set_persistent_variable(std::string name, double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RasterPropMonitor", "Computer_SetPersistentVariable", _args, ::krpc::Connection::Returns::value);
}

inline std::string RasterPropMonitor::Computer::string_variable(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computer_StringVariable", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline RasterPropMonitor::VariableType RasterPropMonitor::Computer::variable_type(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computer_VariableType", _args, ::krpc::Connection::Returns::value);
  RasterPropMonitor::VariableType _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Part RasterPropMonitor::Computer::part() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Computer_get_Part", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Part _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::string> RasterPropMonitor::Computer::format_variables_stream(std::string text) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(text));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_FormatVariables", _args));
}

inline ::krpc::Stream<double> RasterPropMonitor::Computer::number_variable_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_NumberVariable", _args));
}

inline ::krpc::Stream<std::optional<double>> RasterPropMonitor::Computer::persistent_variable_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<std::optional<double>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_PersistentVariable", _args));
}

inline ::krpc::Stream<::krpc::Event> RasterPropMonitor::Computer::persistent_variable_changed_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<::krpc::Event>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_PersistentVariableChanged", _args));
}

inline ::krpc::Stream<void> RasterPropMonitor::Computer::remove_persistent_variable_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_RemovePersistentVariable", _args));
}

inline ::krpc::Stream<void> RasterPropMonitor::Computer::set_persistent_variable_stream(std::string name, double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(value));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_SetPersistentVariable", _args));
}

inline ::krpc::Stream<std::string> RasterPropMonitor::Computer::string_variable_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_StringVariable", _args));
}

inline ::krpc::Stream<RasterPropMonitor::VariableType> RasterPropMonitor::Computer::variable_type_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<RasterPropMonitor::VariableType>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_VariableType", _args));
}

inline ::krpc::Stream<SpaceCenter::Part> RasterPropMonitor::Computer::part_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Part>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Computer_get_Part", _args));
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::format_variables_call(std::string text) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(text));
  return this->_connection.build_call("RasterPropMonitor", "Computer_FormatVariables", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::number_variable_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Computer_NumberVariable", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::persistent_variable_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Computer_PersistentVariable", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::persistent_variable_changed_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Computer_PersistentVariableChanged", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::remove_persistent_variable_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Computer_RemovePersistentVariable", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::set_persistent_variable_call(std::string name, double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RasterPropMonitor", "Computer_SetPersistentVariable", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::string_variable_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Computer_StringVariable", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::variable_type_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Computer_VariableType", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::part_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Computer_get_Part", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::format_variables_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_FormatVariables");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::number_variable_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_NumberVariable");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::persistent_variable_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_PersistentVariable");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::persistent_variable_changed_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_PersistentVariableChanged");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::remove_persistent_variable_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_RemovePersistentVariable");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::set_persistent_variable_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_SetPersistentVariable");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::string_variable_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_StringVariable");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::variable_type_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_VariableType");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Computer::part_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Computer_get_Part");
}

inline RasterPropMonitor::Display::Display():
  RemoteObject("RasterPropMonitor::Display") {}

inline RasterPropMonitor::Display::Display(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "RasterPropMonitor::Display", id) {}

inline ::krpc::Event RasterPropMonitor::Display::button_pressed(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Display_ButtonPressed", _args, ::krpc::Connection::Returns::stream);
  ::krpc::Event _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Event RasterPropMonitor::Display::button_released(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Display_ButtonReleased", _args, ::krpc::Connection::Returns::stream);
  ::krpc::Event _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RasterPropMonitor::Display::clear() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("RasterPropMonitor", "Display_Clear", _args, ::krpc::Connection::Returns::value);
}

inline std::optional<std::string> RasterPropMonitor::Display::image() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Display_get_Image", _args, ::krpc::Connection::Returns::value);
  std::optional<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RasterPropMonitor::Display::set_image(std::optional<std::string> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RasterPropMonitor", "Display_set_Image", _args, ::krpc::Connection::Returns::value);
}

inline std::optional<std::string> RasterPropMonitor::Display::name() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Display_get_Name", _args, ::krpc::Connection::Returns::value);
  std::optional<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool RasterPropMonitor::Display::shown() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Display_get_Shown", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string RasterPropMonitor::Display::text() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Display_get_Text", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RasterPropMonitor::Display::set_text(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RasterPropMonitor", "Display_set_Text", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<::krpc::Event> RasterPropMonitor::Display::button_pressed_stream(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  return ::krpc::Stream<::krpc::Event>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Display_ButtonPressed", _args));
}

inline ::krpc::Stream<::krpc::Event> RasterPropMonitor::Display::button_released_stream(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  return ::krpc::Stream<::krpc::Event>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Display_ButtonReleased", _args));
}

inline ::krpc::Stream<void> RasterPropMonitor::Display::clear_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Display_Clear", _args));
}

inline ::krpc::Stream<std::optional<std::string>> RasterPropMonitor::Display::image_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::optional<std::string>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Display_get_Image", _args));
}

inline ::krpc::Stream<std::optional<std::string>> RasterPropMonitor::Display::name_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::optional<std::string>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Display_get_Name", _args));
}

inline ::krpc::Stream<bool> RasterPropMonitor::Display::shown_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Display_get_Shown", _args));
}

inline ::krpc::Stream<std::string> RasterPropMonitor::Display::text_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Display_get_Text", _args));
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::button_pressed_call(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  return this->_connection.build_call("RasterPropMonitor", "Display_ButtonPressed", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::button_released_call(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  return this->_connection.build_call("RasterPropMonitor", "Display_ButtonReleased", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::clear_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Display_Clear", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::image_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Display_get_Image", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::set_image_call(std::optional<std::string> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RasterPropMonitor", "Display_set_Image", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::name_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Display_get_Name", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::shown_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Display_get_Shown", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::text_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Display_get_Text", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::set_text_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RasterPropMonitor", "Display_set_Text", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::button_pressed_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_ButtonPressed");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::button_released_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_ButtonReleased");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::clear_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_Clear");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::image_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_get_Image");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::set_image_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_set_Image");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::name_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_get_Name");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::shown_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_get_Shown");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::text_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_get_Text");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Display::set_text_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Display_set_Text");
}

inline RasterPropMonitor::ExternalCamera::ExternalCamera():
  RemoteObject("RasterPropMonitor::ExternalCamera") {}

inline RasterPropMonitor::ExternalCamera::ExternalCamera(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "RasterPropMonitor::ExternalCamera", id) {}

inline std::string RasterPropMonitor::ExternalCamera::image(int32_t width, int32_t height, StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  auto _data = this->_connection.invoke("RasterPropMonitor", "ExternalCamera_Image", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float RasterPropMonitor::ExternalCamera::fov() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "ExternalCamera_get_FoV", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RasterPropMonitor::ExternalCamera::set_fov(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RasterPropMonitor", "ExternalCamera_set_FoV", _args, ::krpc::Connection::Returns::value);
}

inline float RasterPropMonitor::ExternalCamera::max_fov() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "ExternalCamera_get_MaxFoV", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float RasterPropMonitor::ExternalCamera::min_fov() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "ExternalCamera_get_MinFoV", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string RasterPropMonitor::ExternalCamera::name() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "ExternalCamera_get_Name", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Part RasterPropMonitor::ExternalCamera::part() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "ExternalCamera_get_Part", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Part _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::string> RasterPropMonitor::ExternalCamera::image_stream(int32_t width, int32_t height, StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "ExternalCamera_Image", _args));
}

inline ::krpc::Stream<float> RasterPropMonitor::ExternalCamera::fov_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_FoV", _args));
}

inline ::krpc::Stream<float> RasterPropMonitor::ExternalCamera::max_fov_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_MaxFoV", _args));
}

inline ::krpc::Stream<float> RasterPropMonitor::ExternalCamera::min_fov_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_MinFoV", _args));
}

inline ::krpc::Stream<std::string> RasterPropMonitor::ExternalCamera::name_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_Name", _args));
}

inline ::krpc::Stream<SpaceCenter::Part> RasterPropMonitor::ExternalCamera::part_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Part>(this->_connection, this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_Part", _args));
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::image_call(int32_t width, int32_t height, StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(height));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  return this->_connection.build_call("RasterPropMonitor", "ExternalCamera_Image", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::fov_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_FoV", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::set_fov_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RasterPropMonitor", "ExternalCamera_set_FoV", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::max_fov_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_MaxFoV", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::min_fov_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_MinFoV", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::name_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_Name", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::part_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "ExternalCamera_get_Part", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::image_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "ExternalCamera_Image");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::fov_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "ExternalCamera_get_FoV");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::set_fov_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "ExternalCamera_set_FoV");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::max_fov_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "ExternalCamera_get_MaxFoV");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::min_fov_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "ExternalCamera_get_MinFoV");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::name_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "ExternalCamera_get_Name");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::ExternalCamera::part_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "ExternalCamera_get_Part");
}

inline RasterPropMonitor::Monitor::Monitor():
  RemoteObject("RasterPropMonitor::Monitor") {}

inline RasterPropMonitor::Monitor::Monitor(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "RasterPropMonitor::Monitor", id) {}

inline void RasterPropMonitor::Monitor::capture_button(std::string name, std::string page) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(page));
  this->_connection.invoke("RasterPropMonitor", "Monitor_CaptureButton", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Event RasterPropMonitor::Monitor::captured_button_pressed(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_CapturedButtonPressed", _args, ::krpc::Connection::Returns::stream);
  ::krpc::Event _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string RasterPropMonitor::Monitor::image(StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_Image", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RasterPropMonitor::Monitor::press_button(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  this->_connection.invoke("RasterPropMonitor", "Monitor_PressButton", _args, ::krpc::Connection::Returns::value);
}

inline void RasterPropMonitor::Monitor::press_page_button(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  this->_connection.invoke("RasterPropMonitor", "Monitor_PressPageButton", _args, ::krpc::Connection::Returns::value);
}

inline void RasterPropMonitor::Monitor::release_capture(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  this->_connection.invoke("RasterPropMonitor", "Monitor_ReleaseCapture", _args, ::krpc::Connection::Returns::value);
}

inline std::string RasterPropMonitor::Monitor::active_page() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_ActivePage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RasterPropMonitor::Monitor::set_active_page(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RasterPropMonitor", "Monitor_set_ActivePage", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<std::string> RasterPropMonitor::Monitor::buttons() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_Buttons", _args, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline StdLib::ColorRGBA RasterPropMonitor::Monitor::default_color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_DefaultColor", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGBA _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline RasterPropMonitor::Display RasterPropMonitor::Monitor::display() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_Display", _args, ::krpc::Connection::Returns::value);
  RasterPropMonitor::Display _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t RasterPropMonitor::Monitor::letter_height() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_LetterHeight", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t RasterPropMonitor::Monitor::letter_width() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_LetterWidth", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<std::string> RasterPropMonitor::Monitor::page_buttons() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_PageButtons", _args, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<std::string> RasterPropMonitor::Monitor::pages() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_Pages", _args, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Part RasterPropMonitor::Monitor::part() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_Part", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Part _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string RasterPropMonitor::Monitor::prop_name() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_PropName", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string RasterPropMonitor::Monitor::raw_text() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_RawText", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t RasterPropMonitor::Monitor::screen_height() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_ScreenHeight", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t RasterPropMonitor::Monitor::screen_pixel_height() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_ScreenPixelHeight", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t RasterPropMonitor::Monitor::screen_pixel_width() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_ScreenPixelWidth", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t RasterPropMonitor::Monitor::screen_width() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_ScreenWidth", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string RasterPropMonitor::Monitor::text() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_Text", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<std::string> RasterPropMonitor::Monitor::variables() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RasterPropMonitor", "Monitor_get_Variables", _args, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<void> RasterPropMonitor::Monitor::capture_button_stream(std::string name, std::string page) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(page));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_CaptureButton", _args));
}

inline ::krpc::Stream<::krpc::Event> RasterPropMonitor::Monitor::captured_button_pressed_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<::krpc::Event>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_CapturedButtonPressed", _args));
}

inline ::krpc::Stream<std::string> RasterPropMonitor::Monitor::image_stream(StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_Image", _args));
}

inline ::krpc::Stream<void> RasterPropMonitor::Monitor::press_button_stream(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_PressButton", _args));
}

inline ::krpc::Stream<void> RasterPropMonitor::Monitor::press_page_button_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_PressPageButton", _args));
}

inline ::krpc::Stream<void> RasterPropMonitor::Monitor::release_capture_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_ReleaseCapture", _args));
}

inline ::krpc::Stream<std::string> RasterPropMonitor::Monitor::active_page_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_ActivePage", _args));
}

inline ::krpc::Stream<std::vector<std::string>> RasterPropMonitor::Monitor::buttons_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_Buttons", _args));
}

inline ::krpc::Stream<StdLib::ColorRGBA> RasterPropMonitor::Monitor::default_color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGBA>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_DefaultColor", _args));
}

inline ::krpc::Stream<RasterPropMonitor::Display> RasterPropMonitor::Monitor::display_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<RasterPropMonitor::Display>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_Display", _args));
}

inline ::krpc::Stream<int32_t> RasterPropMonitor::Monitor::letter_height_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_LetterHeight", _args));
}

inline ::krpc::Stream<int32_t> RasterPropMonitor::Monitor::letter_width_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_LetterWidth", _args));
}

inline ::krpc::Stream<std::vector<std::string>> RasterPropMonitor::Monitor::page_buttons_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_PageButtons", _args));
}

inline ::krpc::Stream<std::vector<std::string>> RasterPropMonitor::Monitor::pages_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_Pages", _args));
}

inline ::krpc::Stream<SpaceCenter::Part> RasterPropMonitor::Monitor::part_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Part>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_Part", _args));
}

inline ::krpc::Stream<std::string> RasterPropMonitor::Monitor::prop_name_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_PropName", _args));
}

inline ::krpc::Stream<std::string> RasterPropMonitor::Monitor::raw_text_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_RawText", _args));
}

inline ::krpc::Stream<int32_t> RasterPropMonitor::Monitor::screen_height_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_ScreenHeight", _args));
}

inline ::krpc::Stream<int32_t> RasterPropMonitor::Monitor::screen_pixel_height_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_ScreenPixelHeight", _args));
}

inline ::krpc::Stream<int32_t> RasterPropMonitor::Monitor::screen_pixel_width_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_ScreenPixelWidth", _args));
}

inline ::krpc::Stream<int32_t> RasterPropMonitor::Monitor::screen_width_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_ScreenWidth", _args));
}

inline ::krpc::Stream<std::string> RasterPropMonitor::Monitor::text_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_Text", _args));
}

inline ::krpc::Stream<std::vector<std::string>> RasterPropMonitor::Monitor::variables_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("RasterPropMonitor", "Monitor_get_Variables", _args));
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::capture_button_call(std::string name, std::string page) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(page));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_CaptureButton", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::captured_button_pressed_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_CapturedButtonPressed", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::image_call(StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_Image", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::press_button_call(int32_t id) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(id));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_PressButton", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::press_page_button_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_PressPageButton", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::release_capture_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_ReleaseCapture", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::active_page_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_ActivePage", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::set_active_page_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_set_ActivePage", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::buttons_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_Buttons", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::default_color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_DefaultColor", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::display_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_Display", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::letter_height_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_LetterHeight", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::letter_width_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_LetterWidth", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::page_buttons_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_PageButtons", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::pages_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_Pages", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::part_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_Part", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::prop_name_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_PropName", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::raw_text_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_RawText", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::screen_height_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_ScreenHeight", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::screen_pixel_height_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_ScreenPixelHeight", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::screen_pixel_width_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_ScreenPixelWidth", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::screen_width_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_ScreenWidth", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::text_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_Text", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::variables_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RasterPropMonitor", "Monitor_get_Variables", _args);
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::capture_button_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_CaptureButton");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::captured_button_pressed_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_CapturedButtonPressed");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::image_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_Image");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::press_button_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_PressButton");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::press_page_button_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_PressPageButton");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::release_capture_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_ReleaseCapture");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::active_page_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_ActivePage");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::set_active_page_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_set_ActivePage");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::buttons_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_Buttons");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::default_color_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_DefaultColor");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::display_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_Display");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::letter_height_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_LetterHeight");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::letter_width_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_LetterWidth");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::page_buttons_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_PageButtons");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::pages_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_Pages");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::part_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_Part");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::prop_name_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_PropName");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::raw_text_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_RawText");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::screen_height_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_ScreenHeight");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::screen_pixel_height_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_ScreenPixelHeight");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::screen_pixel_width_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_ScreenPixelWidth");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::screen_width_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_ScreenWidth");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::text_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_Text");
}

inline ::krpc::schema::ProcedureCall RasterPropMonitor::Monitor::variables_call_template() {
  return ::krpc::Connection::build_call("RasterPropMonitor", "Monitor_get_Variables");
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
