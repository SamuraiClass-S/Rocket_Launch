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
#include <krpc/services/ui.hpp>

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

class Drawing : public ::krpc::RemoteService {
 public:
  explicit Drawing(const ::krpc::Connection& connection);

  // Class forward declarations
  class Arc;
  class Box;
  class Circle;
  class Image;
  class Line;
  class MapMarker;
  class NavballMarker;
  class OrbitPath;
  class Point;
  class Polygon;
  class Polyline;
  class Sphere;
  class Text;

  /**
   * The icon a krpc::services::Drawing::MapMarker is drawn with, from the game's own map icons.
   */
  enum struct MapMarkerIcon {
    /**
     * A plain marker.
     */
    generic = 0,
    /**
     * A celestial body.
     */
    celestial_body = 1,
    /**
     * An apoapsis.
     */
    apoapsis = 2,
    /**
     * A periapsis.
     */
    periapsis = 3,
    /**
     * An ascending node.
     */
    ascending_node = 4,
    /**
     * A descending node.
     */
    descending_node = 5,
    /**
     * A maneuver node.
     */
    maneuver_node = 6,
    /**
     * An encounter with a sphere of influence.
     */
    encounter = 7,
    /**
     * An escape from a sphere of influence.
     */
    escape = 8,
    /**
     * An impact with the surface.
     */
    impact = 9,
    /**
     * A closest approach to a target.
     */
    close_approach = 10,
    /**
     * An intersection with the orbit of a target.
     */
    intersect = 11,
    /**
     * A ship.
     */
    ship = 12,
    /**
     * A probe.
     */
    probe = 13,
    /**
     * A relay.
     */
    relay = 14,
    /**
     * A station.
     */
    station = 15,
    /**
     * A base.
     */
    base = 16,
    /**
     * A lander.
     */
    lander = 17,
    /**
     * A rover.
     */
    rover = 18,
    /**
     * A plane.
     */
    plane = 19,
    /**
     * A kerbal on EVA.
     */
    eva = 20,
    /**
     * A flag.
     */
    flag = 21,
    /**
     * Debris.
     */
    debris = 22,
    /**
     * An asteroid or comet.
     */
    space_object = 23,
    /**
     * Deployed science equipment.
     */
    deployed_science = 24,
    /**
     * A launch site.
     */
    launch_site = 25,
    /**
     * A runway.
     */
    runway = 26,
    /**
     * The Kerbal Space Center.
     */
    ksc = 27
  };

  /**
   * Draw an arc of a circle in the scene.
   * @param center Position of the center of the arc.
   * @param normal Normal of the plane of the arc.
   * @param start_direction Direction from the center to the start of the arc.
   * @param angle Angle of the arc, in radians.
   * @param radius Radius of the arc, in meters.
   * @param reference_frame Reference frame that the position and directions are in.
   * @param visible Whether the arc is visible.
   *
   * The arc turns counterclockwise about the normal, seen from the side it points to.
   * Throws an exception if the normal is zero, or the start direction is parallel to it.
   */
  Drawing::Arc add_arc(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, std::tuple<double, double, double> start_direction, double angle, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  /**
   * Draw the axes of a reference frame in the scene, as arrows from its origin.
   * @param reference_frame The reference frame.
   * @param length The length of each axis.
   * @param visible Whether the axes are visible.
   * @return The lines for the x, y and z axes, colored red, green and blue.
   */
  std::vector<Drawing::Line> add_axes(SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  /**
   * Draw the edges of a box in the scene.
   * @param center Position of the center of the box.
   * @param size Lengths of the sides of the box along its x, y and z axes, in meters.
   * @param reference_frame Reference frame that the position and rotation are in.
   * @param rotation Rotation of the box, as a quaternion.
   * @param visible Whether the box is visible.
   */
  Drawing::Box add_box(std::tuple<double, double, double> center, std::tuple<double, double, double> size, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double, double> rotation, bool visible);

  /**
   * Draw a circle in the scene.
   * @param center Position of the center of the circle.
   * @param normal Normal of the plane of the circle.
   * @param radius Radius of the circle, in meters.
   * @param reference_frame Reference frame that the position and normal are in.
   * @param visible Whether the circle is visible.
   *
   * Throws an exception if the normal is zero.
   */
  Drawing::Circle add_circle(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  /**
   * Draw a direction vector in the scene, starting from the origin of the given reference frame.
   * @param direction Direction to draw the line in.
   * @param reference_frame Reference frame that the direction is in and defines the start position.
   * @param length The length of the line.
   * @param visible Whether the line is visible.
   */
  Drawing::Line add_direction(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  /**
   * Draw a direction vector in the scene, from the center of mass of the active vessel.
   * @param direction Direction to draw the line in.
   * @param reference_frame Reference frame that the direction is in.
   * @param length The length of the line.
   * @param visible Whether the line is visible.
   */
  Drawing::Line add_direction_from_com(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  /**
   * Load an image that markers can be drawn with, from the contents of a PNG or JPEG
   * file. The transparency of a PNG image is kept.
   * @param data The contents of the image file.
   *
   * Throws an exception if the data is not a PNG or JPEG image.
   */
  Drawing::Image add_image(std::string data);

  /**
   * Draw a line in the scene.
   * @param start Position of the start of the line.
   * @param end Position of the end of the line.
   * @param reference_frame Reference frame that the positions are in.
   * @param visible Whether the line is visible.
   */
  Drawing::Line add_line(std::tuple<double, double, double> start, std::tuple<double, double, double> end, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  /**
   * Draw a marker in the map view, with one of the game's own map icons.
   * @param position Position of the marker.
   * @param reference_frame Reference frame that the position is in.
   * @param icon The icon that the marker is drawn with.
   * @param caption The caption shown when the mouse is over the marker.
   * @param visible Whether the marker is visible.
   */
  Drawing::MapMarker add_map_marker(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, Drawing::MapMarkerIcon icon, std::string caption, bool visible);

  /**
   * Draw a marker on the navball, pointing in the given direction.
   * @param direction Direction that the marker points in.
   * @param reference_frame Reference frame that the direction is in.
   * @param visible Whether the marker is visible.
   */
  Drawing::NavballMarker add_navball_marker(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  /**
   * Draw the path of an orbit in the scene.
   * @param orbit The orbit.
   * @param visible Whether the path is visible.
   *
   * The path follows the orbit as it changes, and ends where the orbit leaves the
   * sphere of influence of its body.
   */
  Drawing::OrbitPath add_orbit(SpaceCenter::Orbit orbit, bool visible);

  /**
   * Draw a point in the scene, as a dot that keeps its size on screen.
   * @param position Position of the point.
   * @param reference_frame Reference frame that the position is in.
   * @param visible Whether the point is visible.
   */
  Drawing::Point add_point(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  /**
   * Draw a polygon in the scene, defined by a list of vertices.
   * @param vertices Vertices of the polygon.
   * @param reference_frame Reference frame that the vertices are in.
   * @param visible Whether the polygon is visible.
   */
  Drawing::Polygon add_polygon(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  /**
   * Draw an open line through a list of vertices in the scene.
   * @param vertices Vertices of the line.
   * @param reference_frame Reference frame that the vertices are in.
   * @param visible Whether the line is visible.
   */
  Drawing::Polyline add_polyline(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  /**
   * Draw a solid sphere in the scene.
   * @param center Position of the center of the sphere.
   * @param radius Radius of the sphere, in meters.
   * @param reference_frame Reference frame that the position is in.
   * @param visible Whether the sphere is visible.
   */
  Drawing::Sphere add_sphere(std::tuple<double, double, double> center, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  /**
   * Draw text in the scene.
   * @param text The string to draw.
   * @param reference_frame Reference frame that the text position is in.
   * @param position Position of the text.
   * @param rotation Rotation of the text, as a quaternion.
   * @param visible Whether the text is visible.
   */
  Drawing::Text add_text(std::string text, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::tuple<double, double, double, double> rotation, bool visible);

  /**
   * Remove all objects being drawn.
   * @param client_only If true, only remove objects created by the calling client.
   */
  void clear(bool client_only);

  ::krpc::Stream<Drawing::Arc> add_arc_stream(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, std::tuple<double, double, double> start_direction, double angle, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::Stream<std::vector<Drawing::Line>> add_axes_stream(SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  ::krpc::Stream<Drawing::Box> add_box_stream(std::tuple<double, double, double> center, std::tuple<double, double, double> size, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double, double> rotation, bool visible);

  ::krpc::Stream<Drawing::Circle> add_circle_stream(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::Stream<Drawing::Line> add_direction_stream(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  ::krpc::Stream<Drawing::Line> add_direction_from_com_stream(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  ::krpc::Stream<Drawing::Image> add_image_stream(std::string data);

  ::krpc::Stream<Drawing::Line> add_line_stream(std::tuple<double, double, double> start, std::tuple<double, double, double> end, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::Stream<Drawing::MapMarker> add_map_marker_stream(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, Drawing::MapMarkerIcon icon, std::string caption, bool visible);

  ::krpc::Stream<Drawing::NavballMarker> add_navball_marker_stream(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::Stream<Drawing::OrbitPath> add_orbit_stream(SpaceCenter::Orbit orbit, bool visible);

  ::krpc::Stream<Drawing::Point> add_point_stream(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::Stream<Drawing::Polygon> add_polygon_stream(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::Stream<Drawing::Polyline> add_polyline_stream(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::Stream<Drawing::Sphere> add_sphere_stream(std::tuple<double, double, double> center, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::Stream<Drawing::Text> add_text_stream(std::string text, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::tuple<double, double, double, double> rotation, bool visible);

  ::krpc::Stream<void> clear_stream(bool client_only);

  ::krpc::schema::ProcedureCall add_arc_call(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, std::tuple<double, double, double> start_direction, double angle, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::schema::ProcedureCall add_axes_call(SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  ::krpc::schema::ProcedureCall add_box_call(std::tuple<double, double, double> center, std::tuple<double, double, double> size, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double, double> rotation, bool visible);

  ::krpc::schema::ProcedureCall add_circle_call(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::schema::ProcedureCall add_direction_call(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  ::krpc::schema::ProcedureCall add_direction_from_com_call(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length, bool visible);

  ::krpc::schema::ProcedureCall add_image_call(std::string data);

  ::krpc::schema::ProcedureCall add_line_call(std::tuple<double, double, double> start, std::tuple<double, double, double> end, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::schema::ProcedureCall add_map_marker_call(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, Drawing::MapMarkerIcon icon, std::string caption, bool visible);

  ::krpc::schema::ProcedureCall add_navball_marker_call(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::schema::ProcedureCall add_orbit_call(SpaceCenter::Orbit orbit, bool visible);

  ::krpc::schema::ProcedureCall add_point_call(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::schema::ProcedureCall add_polygon_call(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::schema::ProcedureCall add_polyline_call(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::schema::ProcedureCall add_sphere_call(std::tuple<double, double, double> center, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible);

  ::krpc::schema::ProcedureCall add_text_call(std::string text, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::tuple<double, double, double, double> rotation, bool visible);

  ::krpc::schema::ProcedureCall clear_call(bool client_only);

  static ::krpc::schema::ProcedureCall add_arc_call_template();

  static ::krpc::schema::ProcedureCall add_axes_call_template();

  static ::krpc::schema::ProcedureCall add_box_call_template();

  static ::krpc::schema::ProcedureCall add_circle_call_template();

  static ::krpc::schema::ProcedureCall add_direction_call_template();

  static ::krpc::schema::ProcedureCall add_direction_from_com_call_template();

  static ::krpc::schema::ProcedureCall add_image_call_template();

  static ::krpc::schema::ProcedureCall add_line_call_template();

  static ::krpc::schema::ProcedureCall add_map_marker_call_template();

  static ::krpc::schema::ProcedureCall add_navball_marker_call_template();

  static ::krpc::schema::ProcedureCall add_orbit_call_template();

  static ::krpc::schema::ProcedureCall add_point_call_template();

  static ::krpc::schema::ProcedureCall add_polygon_call_template();

  static ::krpc::schema::ProcedureCall add_polyline_call_template();

  static ::krpc::schema::ProcedureCall add_sphere_call_template();

  static ::krpc::schema::ProcedureCall add_text_call_template();

  static ::krpc::schema::ProcedureCall clear_call_template();

  /**
   * An arc of a circle. Created using krpc::services::Drawing::add_arc().
   */
  class Arc : public ::krpc::RemoteObject<Arc> {
   public:
    Arc();
    Arc(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * Angle of the arc, in radians.
     */
    double angle();

    /**
     * Angle of the arc, in radians.
     */
    void set_angle(double value);

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    float arrow_size();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    void set_arrow_size(float value);

    /**
     * Position of the center of the arc.
     */
    std::tuple<double, double, double> center();

    /**
     * Position of the center of the arc.
     */
    void set_center(std::tuple<double, double, double> value);

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    std::vector<StdLib::ColorRGB> colors();

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    void set_colors(std::vector<StdLib::ColorRGB> value);

    /**
     * Whether the path is drawn as a dashed line.
     */
    bool dashed();

    /**
     * Whether the path is drawn as a dashed line.
     */
    void set_dashed(bool value);

    /**
     * Whether an arrow head is drawn at the end.
     */
    bool end_arrow();

    /**
     * Whether an arrow head is drawn at the end.
     */
    void set_end_arrow(bool value);

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    std::string label();

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    void set_label(std::string value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Normal of the plane of the arc.
     */
    std::tuple<double, double, double> normal();

    /**
     * Normal of the plane of the arc.
     */
    void set_normal(std::tuple<double, double, double> value);

    /**
     * Radius of the arc, in meters.
     */
    double radius();

    /**
     * Radius of the arc, in meters.
     */
    void set_radius(double value);

    /**
     * Reference frame for the positions of the object.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the positions of the object.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Whether an arrow head is drawn at the start.
     */
    bool start_arrow();

    /**
     * Whether an arrow head is drawn at the start.
     */
    void set_start_arrow(bool value);

    /**
     * Direction from the center to the start of the arc.
     */
    std::tuple<double, double, double> start_direction();

    /**
     * Direction from the center to the start of the arc.
     */
    void set_start_direction(std::tuple<double, double, double> value);

    /**
     * The thickness of the path.
     */
    float thickness();

    /**
     * The thickness of the path.
     */
    void set_thickness(float value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<double> angle_stream();

    ::krpc::Stream<float> arrow_size_stream();

    ::krpc::Stream<std::tuple<double, double, double>> center_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::vector<StdLib::ColorRGB>> colors_stream();

    ::krpc::Stream<bool> dashed_stream();

    ::krpc::Stream<bool> end_arrow_stream();

    ::krpc::Stream<std::string> label_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<std::tuple<double, double, double>> normal_stream();

    ::krpc::Stream<double> radius_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<bool> start_arrow_stream();

    ::krpc::Stream<std::tuple<double, double, double>> start_direction_stream();

    ::krpc::Stream<float> thickness_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall angle_call();

    ::krpc::schema::ProcedureCall set_angle_call(double value);

    ::krpc::schema::ProcedureCall arrow_size_call();

    ::krpc::schema::ProcedureCall set_arrow_size_call(float value);

    ::krpc::schema::ProcedureCall center_call();

    ::krpc::schema::ProcedureCall set_center_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall colors_call();

    ::krpc::schema::ProcedureCall set_colors_call(std::vector<StdLib::ColorRGB> value);

    ::krpc::schema::ProcedureCall dashed_call();

    ::krpc::schema::ProcedureCall set_dashed_call(bool value);

    ::krpc::schema::ProcedureCall end_arrow_call();

    ::krpc::schema::ProcedureCall set_end_arrow_call(bool value);

    ::krpc::schema::ProcedureCall label_call();

    ::krpc::schema::ProcedureCall set_label_call(std::string value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall normal_call();

    ::krpc::schema::ProcedureCall set_normal_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall radius_call();

    ::krpc::schema::ProcedureCall set_radius_call(double value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall start_arrow_call();

    ::krpc::schema::ProcedureCall set_start_arrow_call(bool value);

    ::krpc::schema::ProcedureCall start_direction_call();

    ::krpc::schema::ProcedureCall set_start_direction_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall thickness_call();

    ::krpc::schema::ProcedureCall set_thickness_call(float value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall angle_call_template();

    static ::krpc::schema::ProcedureCall set_angle_call_template();

    static ::krpc::schema::ProcedureCall arrow_size_call_template();

    static ::krpc::schema::ProcedureCall set_arrow_size_call_template();

    static ::krpc::schema::ProcedureCall center_call_template();

    static ::krpc::schema::ProcedureCall set_center_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall colors_call_template();

    static ::krpc::schema::ProcedureCall set_colors_call_template();

    static ::krpc::schema::ProcedureCall dashed_call_template();

    static ::krpc::schema::ProcedureCall set_dashed_call_template();

    static ::krpc::schema::ProcedureCall end_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_end_arrow_call_template();

    static ::krpc::schema::ProcedureCall label_call_template();

    static ::krpc::schema::ProcedureCall set_label_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall normal_call_template();

    static ::krpc::schema::ProcedureCall set_normal_call_template();

    static ::krpc::schema::ProcedureCall radius_call_template();

    static ::krpc::schema::ProcedureCall set_radius_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall start_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_start_arrow_call_template();

    static ::krpc::schema::ProcedureCall start_direction_call_template();

    static ::krpc::schema::ProcedureCall set_start_direction_call_template();

    static ::krpc::schema::ProcedureCall thickness_call_template();

    static ::krpc::schema::ProcedureCall set_thickness_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * The edges of a box. Created using krpc::services::Drawing::add_box().
   */
  class Box : public ::krpc::RemoteObject<Box> {
   public:
    Box();
    Box(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * Position of the center of the box.
     */
    std::tuple<double, double, double> center();

    /**
     * Position of the center of the box.
     */
    void set_center(std::tuple<double, double, double> value);

    /**
     * The color of the edges.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the edges.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Reference frame for the position and rotation of the box.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the position and rotation of the box.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Rotation of the box, as a quaternion.
     */
    std::tuple<double, double, double, double> rotation();

    /**
     * Rotation of the box, as a quaternion.
     */
    void set_rotation(std::tuple<double, double, double, double> value);

    /**
     * Lengths of the sides of the box along its x, y and z axes, in meters.
     */
    std::tuple<double, double, double> size();

    /**
     * Lengths of the sides of the box along its x, y and z axes, in meters.
     */
    void set_size(std::tuple<double, double, double> value);

    /**
     * The thickness of the edges.
     */
    float thickness();

    /**
     * The thickness of the edges.
     */
    void set_thickness(float value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<std::tuple<double, double, double>> center_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<std::tuple<double, double, double, double>> rotation_stream();

    ::krpc::Stream<std::tuple<double, double, double>> size_stream();

    ::krpc::Stream<float> thickness_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall center_call();

    ::krpc::schema::ProcedureCall set_center_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall rotation_call();

    ::krpc::schema::ProcedureCall set_rotation_call(std::tuple<double, double, double, double> value);

    ::krpc::schema::ProcedureCall size_call();

    ::krpc::schema::ProcedureCall set_size_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall thickness_call();

    ::krpc::schema::ProcedureCall set_thickness_call(float value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall center_call_template();

    static ::krpc::schema::ProcedureCall set_center_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall rotation_call_template();

    static ::krpc::schema::ProcedureCall set_rotation_call_template();

    static ::krpc::schema::ProcedureCall size_call_template();

    static ::krpc::schema::ProcedureCall set_size_call_template();

    static ::krpc::schema::ProcedureCall thickness_call_template();

    static ::krpc::schema::ProcedureCall set_thickness_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A circle. Created using krpc::services::Drawing::add_circle().
   */
  class Circle : public ::krpc::RemoteObject<Circle> {
   public:
    Circle();
    Circle(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    float arrow_size();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    void set_arrow_size(float value);

    /**
     * Position of the center of the circle.
     */
    std::tuple<double, double, double> center();

    /**
     * Position of the center of the circle.
     */
    void set_center(std::tuple<double, double, double> value);

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    std::vector<StdLib::ColorRGB> colors();

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    void set_colors(std::vector<StdLib::ColorRGB> value);

    /**
     * Whether the path is drawn as a dashed line.
     */
    bool dashed();

    /**
     * Whether the path is drawn as a dashed line.
     */
    void set_dashed(bool value);

    /**
     * Whether an arrow head is drawn at the end.
     */
    bool end_arrow();

    /**
     * Whether an arrow head is drawn at the end.
     */
    void set_end_arrow(bool value);

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    std::string label();

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    void set_label(std::string value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Normal of the plane of the circle.
     */
    std::tuple<double, double, double> normal();

    /**
     * Normal of the plane of the circle.
     */
    void set_normal(std::tuple<double, double, double> value);

    /**
     * Radius of the circle, in meters.
     */
    double radius();

    /**
     * Radius of the circle, in meters.
     */
    void set_radius(double value);

    /**
     * Reference frame for the positions of the object.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the positions of the object.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Whether an arrow head is drawn at the start.
     */
    bool start_arrow();

    /**
     * Whether an arrow head is drawn at the start.
     */
    void set_start_arrow(bool value);

    /**
     * The thickness of the path.
     */
    float thickness();

    /**
     * The thickness of the path.
     */
    void set_thickness(float value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<float> arrow_size_stream();

    ::krpc::Stream<std::tuple<double, double, double>> center_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::vector<StdLib::ColorRGB>> colors_stream();

    ::krpc::Stream<bool> dashed_stream();

    ::krpc::Stream<bool> end_arrow_stream();

    ::krpc::Stream<std::string> label_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<std::tuple<double, double, double>> normal_stream();

    ::krpc::Stream<double> radius_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<bool> start_arrow_stream();

    ::krpc::Stream<float> thickness_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall arrow_size_call();

    ::krpc::schema::ProcedureCall set_arrow_size_call(float value);

    ::krpc::schema::ProcedureCall center_call();

    ::krpc::schema::ProcedureCall set_center_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall colors_call();

    ::krpc::schema::ProcedureCall set_colors_call(std::vector<StdLib::ColorRGB> value);

    ::krpc::schema::ProcedureCall dashed_call();

    ::krpc::schema::ProcedureCall set_dashed_call(bool value);

    ::krpc::schema::ProcedureCall end_arrow_call();

    ::krpc::schema::ProcedureCall set_end_arrow_call(bool value);

    ::krpc::schema::ProcedureCall label_call();

    ::krpc::schema::ProcedureCall set_label_call(std::string value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall normal_call();

    ::krpc::schema::ProcedureCall set_normal_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall radius_call();

    ::krpc::schema::ProcedureCall set_radius_call(double value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall start_arrow_call();

    ::krpc::schema::ProcedureCall set_start_arrow_call(bool value);

    ::krpc::schema::ProcedureCall thickness_call();

    ::krpc::schema::ProcedureCall set_thickness_call(float value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall arrow_size_call_template();

    static ::krpc::schema::ProcedureCall set_arrow_size_call_template();

    static ::krpc::schema::ProcedureCall center_call_template();

    static ::krpc::schema::ProcedureCall set_center_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall colors_call_template();

    static ::krpc::schema::ProcedureCall set_colors_call_template();

    static ::krpc::schema::ProcedureCall dashed_call_template();

    static ::krpc::schema::ProcedureCall set_dashed_call_template();

    static ::krpc::schema::ProcedureCall end_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_end_arrow_call_template();

    static ::krpc::schema::ProcedureCall label_call_template();

    static ::krpc::schema::ProcedureCall set_label_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall normal_call_template();

    static ::krpc::schema::ProcedureCall set_normal_call_template();

    static ::krpc::schema::ProcedureCall radius_call_template();

    static ::krpc::schema::ProcedureCall set_radius_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall start_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_start_arrow_call_template();

    static ::krpc::schema::ProcedureCall thickness_call_template();

    static ::krpc::schema::ProcedureCall set_thickness_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * An image that markers can be drawn with. Created using krpc::services::Drawing::add_image().
   *
   * An image is kept across scene changes, until it is removed or the client that
   * created it disconnects.
   */
  class Image : public ::krpc::RemoteObject<Image> {
   public:
    Image();
    Image(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the image. A marker drawn with it goes back to its own icon.
     */
    void remove();

    /**
     * The height of the image, in pixels.
     */
    int32_t height();

    /**
     * The width of the image, in pixels.
     */
    int32_t width();

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<int32_t> height_stream();

    ::krpc::Stream<int32_t> width_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall height_call();

    ::krpc::schema::ProcedureCall width_call();

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall height_call_template();

    static ::krpc::schema::ProcedureCall width_call_template();
  };

  /**
   * A line. Created using krpc::services::Drawing::add_line().
   */
  class Line : public ::krpc::RemoteObject<Line> {
   public:
    Line();
    Line(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    float arrow_size();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    void set_arrow_size(float value);

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    std::vector<StdLib::ColorRGB> colors();

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    void set_colors(std::vector<StdLib::ColorRGB> value);

    /**
     * Whether the path is drawn as a dashed line.
     */
    bool dashed();

    /**
     * Whether the path is drawn as a dashed line.
     */
    void set_dashed(bool value);

    /**
     * End position of the line.
     */
    std::tuple<double, double, double> end();

    /**
     * End position of the line.
     */
    void set_end(std::tuple<double, double, double> value);

    /**
     * Whether an arrow head is drawn at the end.
     */
    bool end_arrow();

    /**
     * Whether an arrow head is drawn at the end.
     */
    void set_end_arrow(bool value);

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    std::string label();

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    void set_label(std::string value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Reference frame for the positions of the object.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the positions of the object.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Start position of the line.
     */
    std::tuple<double, double, double> start();

    /**
     * Start position of the line.
     */
    void set_start(std::tuple<double, double, double> value);

    /**
     * Whether an arrow head is drawn at the start.
     */
    bool start_arrow();

    /**
     * Whether an arrow head is drawn at the start.
     */
    void set_start_arrow(bool value);

    /**
     * The thickness of the path.
     */
    float thickness();

    /**
     * The thickness of the path.
     */
    void set_thickness(float value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<float> arrow_size_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::vector<StdLib::ColorRGB>> colors_stream();

    ::krpc::Stream<bool> dashed_stream();

    ::krpc::Stream<std::tuple<double, double, double>> end_stream();

    ::krpc::Stream<bool> end_arrow_stream();

    ::krpc::Stream<std::string> label_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<std::tuple<double, double, double>> start_stream();

    ::krpc::Stream<bool> start_arrow_stream();

    ::krpc::Stream<float> thickness_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall arrow_size_call();

    ::krpc::schema::ProcedureCall set_arrow_size_call(float value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall colors_call();

    ::krpc::schema::ProcedureCall set_colors_call(std::vector<StdLib::ColorRGB> value);

    ::krpc::schema::ProcedureCall dashed_call();

    ::krpc::schema::ProcedureCall set_dashed_call(bool value);

    ::krpc::schema::ProcedureCall end_call();

    ::krpc::schema::ProcedureCall set_end_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall end_arrow_call();

    ::krpc::schema::ProcedureCall set_end_arrow_call(bool value);

    ::krpc::schema::ProcedureCall label_call();

    ::krpc::schema::ProcedureCall set_label_call(std::string value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall start_call();

    ::krpc::schema::ProcedureCall set_start_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall start_arrow_call();

    ::krpc::schema::ProcedureCall set_start_arrow_call(bool value);

    ::krpc::schema::ProcedureCall thickness_call();

    ::krpc::schema::ProcedureCall set_thickness_call(float value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall arrow_size_call_template();

    static ::krpc::schema::ProcedureCall set_arrow_size_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall colors_call_template();

    static ::krpc::schema::ProcedureCall set_colors_call_template();

    static ::krpc::schema::ProcedureCall dashed_call_template();

    static ::krpc::schema::ProcedureCall set_dashed_call_template();

    static ::krpc::schema::ProcedureCall end_call_template();

    static ::krpc::schema::ProcedureCall set_end_call_template();

    static ::krpc::schema::ProcedureCall end_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_end_arrow_call_template();

    static ::krpc::schema::ProcedureCall label_call_template();

    static ::krpc::schema::ProcedureCall set_label_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall start_call_template();

    static ::krpc::schema::ProcedureCall set_start_call_template();

    static ::krpc::schema::ProcedureCall start_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_start_arrow_call_template();

    static ::krpc::schema::ProcedureCall thickness_call_template();

    static ::krpc::schema::ProcedureCall set_thickness_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A marker drawn in the map view, with one of the game's own map icons. Created using
   * krpc::services::Drawing::add_map_marker().
   */
  class MapMarker : public ::krpc::RemoteObject<MapMarker> {
   public:
    MapMarker();
    MapMarker(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the marker.
     */
    void remove();

    /**
     * The caption shown when the mouse is over the marker.
     */
    std::string caption();

    /**
     * The caption shown when the mouse is over the marker.
     */
    void set_caption(std::string value);

    /**
     * The color of the marker.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the marker.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * The icon that the marker is drawn with.
     */
    Drawing::MapMarkerIcon icon();

    /**
     * The icon that the marker is drawn with.
     */
    void set_icon(Drawing::MapMarkerIcon value);

    /**
     * The image that the marker is drawn with in place of its icon, or null to draw the
     * icon.
     */
    std::optional<Drawing::Image> image();

    /**
     * The image that the marker is drawn with in place of its icon, or null to draw the
     * icon.
     */
    void set_image(std::optional<Drawing::Image> value);

    /**
     * Position of the marker.
     */
    std::tuple<double, double, double> position();

    /**
     * Position of the marker.
     */
    void set_position(std::tuple<double, double, double> value);

    /**
     * Reference frame that the position of the marker is in.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame that the position of the marker is in.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Whether the marker is visible.
     */
    bool visible();

    /**
     * Whether the marker is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<std::string> caption_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<Drawing::MapMarkerIcon> icon_stream();

    ::krpc::Stream<std::optional<Drawing::Image>> image_stream();

    ::krpc::Stream<std::tuple<double, double, double>> position_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall caption_call();

    ::krpc::schema::ProcedureCall set_caption_call(std::string value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall icon_call();

    ::krpc::schema::ProcedureCall set_icon_call(Drawing::MapMarkerIcon value);

    ::krpc::schema::ProcedureCall image_call();

    ::krpc::schema::ProcedureCall set_image_call(std::optional<Drawing::Image> value);

    ::krpc::schema::ProcedureCall position_call();

    ::krpc::schema::ProcedureCall set_position_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall caption_call_template();

    static ::krpc::schema::ProcedureCall set_caption_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall icon_call_template();

    static ::krpc::schema::ProcedureCall set_icon_call_template();

    static ::krpc::schema::ProcedureCall image_call_template();

    static ::krpc::schema::ProcedureCall set_image_call_template();

    static ::krpc::schema::ProcedureCall position_call_template();

    static ::krpc::schema::ProcedureCall set_position_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A marker drawn on the navball. Created using krpc::services::Drawing::add_navball_marker().
   */
  class NavballMarker : public ::krpc::RemoteObject<NavballMarker> {
   public:
    NavballMarker();
    NavballMarker(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the marker.
     */
    void remove();

    /**
     * A list of all available icons, taken from "GameData/Squad/Contracts/Icons/".
     */
    static std::vector<std::string> available_icons(::krpc::Connection& connection);

    /**
     * Set the color
     */
    StdLib::ColorRGB color();

    /**
     * Set the color
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * Direction that the marker is drawn at.
     */
    std::tuple<double, double, double> direction();

    /**
     * Direction that the marker is drawn at.
     */
    void set_direction(std::tuple<double, double, double> value);

    /**
     * The icon that the marker is drawn with.
     * See krpc::services::Drawing::NavballMarker::available_icons() for the icons that can be used.
     */
    std::string icon();

    /**
     * The icon that the marker is drawn with.
     * See krpc::services::Drawing::NavballMarker::available_icons() for the icons that can be used.
     */
    void set_icon(std::string value);

    /**
     * The image that the marker is drawn with in place of its icon, or null to draw the
     * icon.
     */
    std::optional<Drawing::Image> image();

    /**
     * The image that the marker is drawn with in place of its icon, or null to draw the
     * icon.
     */
    void set_image(std::optional<Drawing::Image> value);

    /**
     * Reference frame that the direction of the marker is in.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame that the direction of the marker is in.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Size of the marker, relative to the size of the navball's own markers.
     */
    float size();

    /**
     * Size of the marker, relative to the size of the navball's own markers.
     */
    void set_size(float value);

    /**
     * Whether the marker is visible.
     *
     * A visible marker is still hidden while it is on the far side of the navball.
     */
    bool visible();

    /**
     * Whether the marker is visible.
     *
     * A visible marker is still hidden while it is on the far side of the navball.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    static ::krpc::Stream<std::vector<std::string>> available_icons_stream(::krpc::Connection& connection);

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::tuple<double, double, double>> direction_stream();

    ::krpc::Stream<std::string> icon_stream();

    ::krpc::Stream<std::optional<Drawing::Image>> image_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<float> size_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    static ::krpc::schema::ProcedureCall available_icons_call(::krpc::Connection& connection);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall direction_call();

    ::krpc::schema::ProcedureCall set_direction_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall icon_call();

    ::krpc::schema::ProcedureCall set_icon_call(std::string value);

    ::krpc::schema::ProcedureCall image_call();

    ::krpc::schema::ProcedureCall set_image_call(std::optional<Drawing::Image> value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall size_call();

    ::krpc::schema::ProcedureCall set_size_call(float value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall available_icons_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall direction_call_template();

    static ::krpc::schema::ProcedureCall set_direction_call_template();

    static ::krpc::schema::ProcedureCall icon_call_template();

    static ::krpc::schema::ProcedureCall set_icon_call_template();

    static ::krpc::schema::ProcedureCall image_call_template();

    static ::krpc::schema::ProcedureCall set_image_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall size_call_template();

    static ::krpc::schema::ProcedureCall set_size_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();

    /**
     * The static methods of Drawing::NavballMarker, bound to a connection.
     */
    class Bound {
     public:
      explicit Bound(const ::krpc::Connection& connection);

      /**
       * A list of all available icons, taken from "GameData/Squad/Contracts/Icons/".
       */
      std::vector<std::string> available_icons() const;

     private:
      mutable ::krpc::Connection _connection;
    };

    /**
     * Binds the static methods of Drawing::NavballMarker to a connection.
     * @param connection The connection the methods are called on.
     * @return The bound methods.
     */
    static Bound bind(const ::krpc::Connection& connection);
  };

  /**
   * The path of an orbit. Created using krpc::services::Drawing::add_orbit().
   */
  class OrbitPath : public ::krpc::RemoteObject<OrbitPath> {
   public:
    OrbitPath();
    OrbitPath(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    float arrow_size();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    void set_arrow_size(float value);

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    std::vector<StdLib::ColorRGB> colors();

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    void set_colors(std::vector<StdLib::ColorRGB> value);

    /**
     * Whether the path is drawn as a dashed line.
     */
    bool dashed();

    /**
     * Whether the path is drawn as a dashed line.
     */
    void set_dashed(bool value);

    /**
     * Whether an arrow head is drawn at the end.
     */
    bool end_arrow();

    /**
     * Whether an arrow head is drawn at the end.
     */
    void set_end_arrow(bool value);

    /**
     * The true anomaly at which the path ends, in radians.
     *
     * Setting this sets krpc::services::Drawing::OrbitPath::whole_orbit() to false.
     */
    double end_true_anomaly();

    /**
     * The true anomaly at which the path ends, in radians.
     *
     * Setting this sets krpc::services::Drawing::OrbitPath::whole_orbit() to false.
     */
    void set_end_true_anomaly(double value);

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    std::string label();

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    void set_label(std::string value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * The orbit.
     */
    SpaceCenter::Orbit orbit();

    /**
     * The orbit.
     */
    void set_orbit(SpaceCenter::Orbit value);

    /**
     * Whether an arrow head is drawn at the start.
     */
    bool start_arrow();

    /**
     * Whether an arrow head is drawn at the start.
     */
    void set_start_arrow(bool value);

    /**
     * The true anomaly at which the path starts, in radians.
     *
     * Setting this sets krpc::services::Drawing::OrbitPath::whole_orbit() to false.
     */
    double start_true_anomaly();

    /**
     * The true anomaly at which the path starts, in radians.
     *
     * Setting this sets krpc::services::Drawing::OrbitPath::whole_orbit() to false.
     */
    void set_start_true_anomaly(double value);

    /**
     * The thickness of the path.
     */
    float thickness();

    /**
     * The thickness of the path.
     */
    void set_thickness(float value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    /**
     * Whether the whole orbit is drawn, up to where it leaves the sphere of influence of
     * its body. When false, the orbit is drawn from krpc::services::Drawing::OrbitPath::start_true_anomaly()
     * to krpc::services::Drawing::OrbitPath::end_true_anomaly().
     */
    bool whole_orbit();

    /**
     * Whether the whole orbit is drawn, up to where it leaves the sphere of influence of
     * its body. When false, the orbit is drawn from krpc::services::Drawing::OrbitPath::start_true_anomaly()
     * to krpc::services::Drawing::OrbitPath::end_true_anomaly().
     */
    void set_whole_orbit(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<float> arrow_size_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::vector<StdLib::ColorRGB>> colors_stream();

    ::krpc::Stream<bool> dashed_stream();

    ::krpc::Stream<bool> end_arrow_stream();

    ::krpc::Stream<double> end_true_anomaly_stream();

    ::krpc::Stream<std::string> label_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<SpaceCenter::Orbit> orbit_stream();

    ::krpc::Stream<bool> start_arrow_stream();

    ::krpc::Stream<double> start_true_anomaly_stream();

    ::krpc::Stream<float> thickness_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::Stream<bool> whole_orbit_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall arrow_size_call();

    ::krpc::schema::ProcedureCall set_arrow_size_call(float value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall colors_call();

    ::krpc::schema::ProcedureCall set_colors_call(std::vector<StdLib::ColorRGB> value);

    ::krpc::schema::ProcedureCall dashed_call();

    ::krpc::schema::ProcedureCall set_dashed_call(bool value);

    ::krpc::schema::ProcedureCall end_arrow_call();

    ::krpc::schema::ProcedureCall set_end_arrow_call(bool value);

    ::krpc::schema::ProcedureCall end_true_anomaly_call();

    ::krpc::schema::ProcedureCall set_end_true_anomaly_call(double value);

    ::krpc::schema::ProcedureCall label_call();

    ::krpc::schema::ProcedureCall set_label_call(std::string value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall orbit_call();

    ::krpc::schema::ProcedureCall set_orbit_call(SpaceCenter::Orbit value);

    ::krpc::schema::ProcedureCall start_arrow_call();

    ::krpc::schema::ProcedureCall set_start_arrow_call(bool value);

    ::krpc::schema::ProcedureCall start_true_anomaly_call();

    ::krpc::schema::ProcedureCall set_start_true_anomaly_call(double value);

    ::krpc::schema::ProcedureCall thickness_call();

    ::krpc::schema::ProcedureCall set_thickness_call(float value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    ::krpc::schema::ProcedureCall whole_orbit_call();

    ::krpc::schema::ProcedureCall set_whole_orbit_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall arrow_size_call_template();

    static ::krpc::schema::ProcedureCall set_arrow_size_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall colors_call_template();

    static ::krpc::schema::ProcedureCall set_colors_call_template();

    static ::krpc::schema::ProcedureCall dashed_call_template();

    static ::krpc::schema::ProcedureCall set_dashed_call_template();

    static ::krpc::schema::ProcedureCall end_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_end_arrow_call_template();

    static ::krpc::schema::ProcedureCall end_true_anomaly_call_template();

    static ::krpc::schema::ProcedureCall set_end_true_anomaly_call_template();

    static ::krpc::schema::ProcedureCall label_call_template();

    static ::krpc::schema::ProcedureCall set_label_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall orbit_call_template();

    static ::krpc::schema::ProcedureCall set_orbit_call_template();

    static ::krpc::schema::ProcedureCall start_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_start_arrow_call_template();

    static ::krpc::schema::ProcedureCall start_true_anomaly_call_template();

    static ::krpc::schema::ProcedureCall set_start_true_anomaly_call_template();

    static ::krpc::schema::ProcedureCall thickness_call_template();

    static ::krpc::schema::ProcedureCall set_thickness_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();

    static ::krpc::schema::ProcedureCall whole_orbit_call_template();

    static ::krpc::schema::ProcedureCall set_whole_orbit_call_template();
  };

  /**
   * A point, drawn as a dot that keeps its size on screen. Created using
   * krpc::services::Drawing::add_point().
   */
  class Point : public ::krpc::RemoteObject<Point> {
   public:
    Point();
    Point(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * The color of the object.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the object.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Position of the point.
     */
    std::tuple<double, double, double> position();

    /**
     * Position of the point.
     */
    void set_position(std::tuple<double, double, double> value);

    /**
     * Reference frame for the positions of the object.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the positions of the object.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Diameter of the point, in pixels.
     */
    float size();

    /**
     * Diameter of the point, in pixels.
     */
    void set_size(float value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<std::tuple<double, double, double>> position_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<float> size_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall position_call();

    ::krpc::schema::ProcedureCall set_position_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall size_call();

    ::krpc::schema::ProcedureCall set_size_call(float value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall position_call_template();

    static ::krpc::schema::ProcedureCall set_position_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall size_call_template();

    static ::krpc::schema::ProcedureCall set_size_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A polygon. Created using krpc::services::Drawing::add_polygon().
   */
  class Polygon : public ::krpc::RemoteObject<Polygon> {
   public:
    Polygon();
    Polygon(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    float arrow_size();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    void set_arrow_size(float value);

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    std::vector<StdLib::ColorRGB> colors();

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    void set_colors(std::vector<StdLib::ColorRGB> value);

    /**
     * Whether the path is drawn as a dashed line.
     */
    bool dashed();

    /**
     * Whether the path is drawn as a dashed line.
     */
    void set_dashed(bool value);

    /**
     * Whether an arrow head is drawn at the end.
     */
    bool end_arrow();

    /**
     * Whether an arrow head is drawn at the end.
     */
    void set_end_arrow(bool value);

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    std::string label();

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    void set_label(std::string value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Reference frame for the positions of the object.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the positions of the object.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Whether an arrow head is drawn at the start.
     */
    bool start_arrow();

    /**
     * Whether an arrow head is drawn at the start.
     */
    void set_start_arrow(bool value);

    /**
     * The thickness of the path.
     */
    float thickness();

    /**
     * The thickness of the path.
     */
    void set_thickness(float value);

    /**
     * Vertices for the polygon.
     */
    std::vector<std::tuple<double, double, double> > vertices();

    /**
     * Vertices for the polygon.
     */
    void set_vertices(std::vector<std::tuple<double, double, double> > value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<float> arrow_size_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::vector<StdLib::ColorRGB>> colors_stream();

    ::krpc::Stream<bool> dashed_stream();

    ::krpc::Stream<bool> end_arrow_stream();

    ::krpc::Stream<std::string> label_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<bool> start_arrow_stream();

    ::krpc::Stream<float> thickness_stream();

    ::krpc::Stream<std::vector<std::tuple<double, double, double> >> vertices_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall arrow_size_call();

    ::krpc::schema::ProcedureCall set_arrow_size_call(float value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall colors_call();

    ::krpc::schema::ProcedureCall set_colors_call(std::vector<StdLib::ColorRGB> value);

    ::krpc::schema::ProcedureCall dashed_call();

    ::krpc::schema::ProcedureCall set_dashed_call(bool value);

    ::krpc::schema::ProcedureCall end_arrow_call();

    ::krpc::schema::ProcedureCall set_end_arrow_call(bool value);

    ::krpc::schema::ProcedureCall label_call();

    ::krpc::schema::ProcedureCall set_label_call(std::string value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall start_arrow_call();

    ::krpc::schema::ProcedureCall set_start_arrow_call(bool value);

    ::krpc::schema::ProcedureCall thickness_call();

    ::krpc::schema::ProcedureCall set_thickness_call(float value);

    ::krpc::schema::ProcedureCall vertices_call();

    ::krpc::schema::ProcedureCall set_vertices_call(std::vector<std::tuple<double, double, double> > value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall arrow_size_call_template();

    static ::krpc::schema::ProcedureCall set_arrow_size_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall colors_call_template();

    static ::krpc::schema::ProcedureCall set_colors_call_template();

    static ::krpc::schema::ProcedureCall dashed_call_template();

    static ::krpc::schema::ProcedureCall set_dashed_call_template();

    static ::krpc::schema::ProcedureCall end_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_end_arrow_call_template();

    static ::krpc::schema::ProcedureCall label_call_template();

    static ::krpc::schema::ProcedureCall set_label_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall start_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_start_arrow_call_template();

    static ::krpc::schema::ProcedureCall thickness_call_template();

    static ::krpc::schema::ProcedureCall set_thickness_call_template();

    static ::krpc::schema::ProcedureCall vertices_call_template();

    static ::krpc::schema::ProcedureCall set_vertices_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A line through a list of vertices, open at its ends. Created using
   * krpc::services::Drawing::add_polyline().
   */
  class Polyline : public ::krpc::RemoteObject<Polyline> {
   public:
    Polyline();
    Polyline(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    float arrow_size();

    /**
     * The size of the arrow heads, relative to the thickness.
     */
    void set_arrow_size(float value);

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the path.
     *
     * For a path drawn with more than one color, this is the color at its start.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    std::vector<StdLib::ColorRGB> colors();

    /**
     * The colors of the path, blended evenly from its start to its end.
     *
     * Throws an exception if the list is empty or holds more than 8 colors.
     */
    void set_colors(std::vector<StdLib::ColorRGB> value);

    /**
     * Whether the path is drawn as a dashed line.
     */
    bool dashed();

    /**
     * Whether the path is drawn as a dashed line.
     */
    void set_dashed(bool value);

    /**
     * Whether an arrow head is drawn at the end.
     */
    bool end_arrow();

    /**
     * Whether an arrow head is drawn at the end.
     */
    void set_end_arrow(bool value);

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    std::string label();

    /**
     * Text drawn halfway along the path, facing the camera. Empty for no label.
     */
    void set_label(std::string value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Reference frame for the positions of the object.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the positions of the object.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Whether an arrow head is drawn at the start.
     */
    bool start_arrow();

    /**
     * Whether an arrow head is drawn at the start.
     */
    void set_start_arrow(bool value);

    /**
     * The thickness of the path.
     */
    float thickness();

    /**
     * The thickness of the path.
     */
    void set_thickness(float value);

    /**
     * Vertices for the polyline.
     */
    std::vector<std::tuple<double, double, double> > vertices();

    /**
     * Vertices for the polyline.
     */
    void set_vertices(std::vector<std::tuple<double, double, double> > value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<float> arrow_size_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::vector<StdLib::ColorRGB>> colors_stream();

    ::krpc::Stream<bool> dashed_stream();

    ::krpc::Stream<bool> end_arrow_stream();

    ::krpc::Stream<std::string> label_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<bool> start_arrow_stream();

    ::krpc::Stream<float> thickness_stream();

    ::krpc::Stream<std::vector<std::tuple<double, double, double> >> vertices_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall arrow_size_call();

    ::krpc::schema::ProcedureCall set_arrow_size_call(float value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall colors_call();

    ::krpc::schema::ProcedureCall set_colors_call(std::vector<StdLib::ColorRGB> value);

    ::krpc::schema::ProcedureCall dashed_call();

    ::krpc::schema::ProcedureCall set_dashed_call(bool value);

    ::krpc::schema::ProcedureCall end_arrow_call();

    ::krpc::schema::ProcedureCall set_end_arrow_call(bool value);

    ::krpc::schema::ProcedureCall label_call();

    ::krpc::schema::ProcedureCall set_label_call(std::string value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall start_arrow_call();

    ::krpc::schema::ProcedureCall set_start_arrow_call(bool value);

    ::krpc::schema::ProcedureCall thickness_call();

    ::krpc::schema::ProcedureCall set_thickness_call(float value);

    ::krpc::schema::ProcedureCall vertices_call();

    ::krpc::schema::ProcedureCall set_vertices_call(std::vector<std::tuple<double, double, double> > value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall arrow_size_call_template();

    static ::krpc::schema::ProcedureCall set_arrow_size_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall colors_call_template();

    static ::krpc::schema::ProcedureCall set_colors_call_template();

    static ::krpc::schema::ProcedureCall dashed_call_template();

    static ::krpc::schema::ProcedureCall set_dashed_call_template();

    static ::krpc::schema::ProcedureCall end_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_end_arrow_call_template();

    static ::krpc::schema::ProcedureCall label_call_template();

    static ::krpc::schema::ProcedureCall set_label_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall start_arrow_call_template();

    static ::krpc::schema::ProcedureCall set_start_arrow_call_template();

    static ::krpc::schema::ProcedureCall thickness_call_template();

    static ::krpc::schema::ProcedureCall set_thickness_call_template();

    static ::krpc::schema::ProcedureCall vertices_call_template();

    static ::krpc::schema::ProcedureCall set_vertices_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * A solid sphere. Created using krpc::services::Drawing::add_sphere().
   *
   * The sphere is drawn with an additive material, so a darker color draws it more
   * transparent.
   */
  class Sphere : public ::krpc::RemoteObject<Sphere> {
   public:
    Sphere();
    Sphere(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * Position of the center of the sphere.
     */
    std::tuple<double, double, double> center();

    /**
     * Position of the center of the sphere.
     */
    void set_center(std::tuple<double, double, double> value);

    /**
     * The color of the object.
     */
    StdLib::ColorRGB color();

    /**
     * The color of the object.
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Radius of the sphere, in meters.
     */
    double radius();

    /**
     * Radius of the sphere, in meters.
     */
    void set_radius(double value);

    /**
     * Reference frame for the positions of the object.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the positions of the object.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<std::tuple<double, double, double>> center_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<double> radius_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall center_call();

    ::krpc::schema::ProcedureCall set_center_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall radius_call();

    ::krpc::schema::ProcedureCall set_radius_call(double value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall center_call_template();

    static ::krpc::schema::ProcedureCall set_center_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall radius_call_template();

    static ::krpc::schema::ProcedureCall set_radius_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();
  };

  /**
   * Text. Created using krpc::services::Drawing::add_text().
   */
  class Text : public ::krpc::RemoteObject<Text> {
   public:
    Text();
    Text(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Remove the object.
     */
    void remove();

    /**
     * A list of all available fonts.
     */
    static std::vector<std::string> available_fonts(::krpc::Connection& connection);

    /**
     * Alignment.
     */
    UI::TextAlignment alignment();

    /**
     * Alignment.
     */
    void set_alignment(UI::TextAlignment value);

    /**
     * Anchor.
     */
    UI::TextAnchor anchor();

    /**
     * Anchor.
     */
    void set_anchor(UI::TextAnchor value);

    /**
     * Character size.
     */
    float character_size();

    /**
     * Character size.
     */
    void set_character_size(float value);

    /**
     * Set the color
     */
    StdLib::ColorRGB color();

    /**
     * Set the color
     */
    void set_color(StdLib::ColorRGB value);

    /**
     * The text string
     */
    std::string content();

    /**
     * The text string
     */
    void set_content(std::string value);

    /**
     * Whether the text turns to face the camera, in place of its krpc::services::Drawing::Text::rotation().
     */
    bool face_camera();

    /**
     * Whether the text turns to face the camera, in place of its krpc::services::Drawing::Text::rotation().
     */
    void set_face_camera(bool value);

    /**
     * Name of the font
     */
    std::string font();

    /**
     * Name of the font
     */
    void set_font(std::string value);

    /**
     * Line spacing.
     */
    float line_spacing();

    /**
     * Line spacing.
     */
    void set_line_spacing(float value);

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    std::string material();

    /**
     * Material used to render the object.
     * Creates the material from a shader with the given name.
     */
    void set_material(std::string value);

    /**
     * Position of the text.
     */
    std::tuple<double, double, double> position();

    /**
     * Position of the text.
     */
    void set_position(std::tuple<double, double, double> value);

    /**
     * Reference frame for the positions of the object.
     */
    SpaceCenter::ReferenceFrame reference_frame();

    /**
     * Reference frame for the positions of the object.
     */
    void set_reference_frame(SpaceCenter::ReferenceFrame value);

    /**
     * Rotation of the text as a quaternion.
     */
    std::tuple<double, double, double, double> rotation();

    /**
     * Rotation of the text as a quaternion.
     */
    void set_rotation(std::tuple<double, double, double, double> value);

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
     * Whether the object is visible.
     */
    bool visible();

    /**
     * Whether the object is visible.
     */
    void set_visible(bool value);

    ::krpc::Stream<void> remove_stream();

    static ::krpc::Stream<std::vector<std::string>> available_fonts_stream(::krpc::Connection& connection);

    ::krpc::Stream<UI::TextAlignment> alignment_stream();

    ::krpc::Stream<UI::TextAnchor> anchor_stream();

    ::krpc::Stream<float> character_size_stream();

    ::krpc::Stream<StdLib::ColorRGB> color_stream();

    ::krpc::Stream<std::string> content_stream();

    ::krpc::Stream<bool> face_camera_stream();

    ::krpc::Stream<std::string> font_stream();

    ::krpc::Stream<float> line_spacing_stream();

    ::krpc::Stream<std::string> material_stream();

    ::krpc::Stream<std::tuple<double, double, double>> position_stream();

    ::krpc::Stream<SpaceCenter::ReferenceFrame> reference_frame_stream();

    ::krpc::Stream<std::tuple<double, double, double, double>> rotation_stream();

    ::krpc::Stream<int32_t> size_stream();

    ::krpc::Stream<UI::FontStyle> style_stream();

    ::krpc::Stream<bool> visible_stream();

    ::krpc::schema::ProcedureCall remove_call();

    static ::krpc::schema::ProcedureCall available_fonts_call(::krpc::Connection& connection);

    ::krpc::schema::ProcedureCall alignment_call();

    ::krpc::schema::ProcedureCall set_alignment_call(UI::TextAlignment value);

    ::krpc::schema::ProcedureCall anchor_call();

    ::krpc::schema::ProcedureCall set_anchor_call(UI::TextAnchor value);

    ::krpc::schema::ProcedureCall character_size_call();

    ::krpc::schema::ProcedureCall set_character_size_call(float value);

    ::krpc::schema::ProcedureCall color_call();

    ::krpc::schema::ProcedureCall set_color_call(StdLib::ColorRGB value);

    ::krpc::schema::ProcedureCall content_call();

    ::krpc::schema::ProcedureCall set_content_call(std::string value);

    ::krpc::schema::ProcedureCall face_camera_call();

    ::krpc::schema::ProcedureCall set_face_camera_call(bool value);

    ::krpc::schema::ProcedureCall font_call();

    ::krpc::schema::ProcedureCall set_font_call(std::string value);

    ::krpc::schema::ProcedureCall line_spacing_call();

    ::krpc::schema::ProcedureCall set_line_spacing_call(float value);

    ::krpc::schema::ProcedureCall material_call();

    ::krpc::schema::ProcedureCall set_material_call(std::string value);

    ::krpc::schema::ProcedureCall position_call();

    ::krpc::schema::ProcedureCall set_position_call(std::tuple<double, double, double> value);

    ::krpc::schema::ProcedureCall reference_frame_call();

    ::krpc::schema::ProcedureCall set_reference_frame_call(SpaceCenter::ReferenceFrame value);

    ::krpc::schema::ProcedureCall rotation_call();

    ::krpc::schema::ProcedureCall set_rotation_call(std::tuple<double, double, double, double> value);

    ::krpc::schema::ProcedureCall size_call();

    ::krpc::schema::ProcedureCall set_size_call(int32_t value);

    ::krpc::schema::ProcedureCall style_call();

    ::krpc::schema::ProcedureCall set_style_call(UI::FontStyle value);

    ::krpc::schema::ProcedureCall visible_call();

    ::krpc::schema::ProcedureCall set_visible_call(bool value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall available_fonts_call_template();

    static ::krpc::schema::ProcedureCall alignment_call_template();

    static ::krpc::schema::ProcedureCall set_alignment_call_template();

    static ::krpc::schema::ProcedureCall anchor_call_template();

    static ::krpc::schema::ProcedureCall set_anchor_call_template();

    static ::krpc::schema::ProcedureCall character_size_call_template();

    static ::krpc::schema::ProcedureCall set_character_size_call_template();

    static ::krpc::schema::ProcedureCall color_call_template();

    static ::krpc::schema::ProcedureCall set_color_call_template();

    static ::krpc::schema::ProcedureCall content_call_template();

    static ::krpc::schema::ProcedureCall set_content_call_template();

    static ::krpc::schema::ProcedureCall face_camera_call_template();

    static ::krpc::schema::ProcedureCall set_face_camera_call_template();

    static ::krpc::schema::ProcedureCall font_call_template();

    static ::krpc::schema::ProcedureCall set_font_call_template();

    static ::krpc::schema::ProcedureCall line_spacing_call_template();

    static ::krpc::schema::ProcedureCall set_line_spacing_call_template();

    static ::krpc::schema::ProcedureCall material_call_template();

    static ::krpc::schema::ProcedureCall set_material_call_template();

    static ::krpc::schema::ProcedureCall position_call_template();

    static ::krpc::schema::ProcedureCall set_position_call_template();

    static ::krpc::schema::ProcedureCall reference_frame_call_template();

    static ::krpc::schema::ProcedureCall set_reference_frame_call_template();

    static ::krpc::schema::ProcedureCall rotation_call_template();

    static ::krpc::schema::ProcedureCall set_rotation_call_template();

    static ::krpc::schema::ProcedureCall size_call_template();

    static ::krpc::schema::ProcedureCall set_size_call_template();

    static ::krpc::schema::ProcedureCall style_call_template();

    static ::krpc::schema::ProcedureCall set_style_call_template();

    static ::krpc::schema::ProcedureCall visible_call_template();

    static ::krpc::schema::ProcedureCall set_visible_call_template();

    /**
     * The static methods of Drawing::Text, bound to a connection.
     */
    class Bound {
     public:
      explicit Bound(const ::krpc::Connection& connection);

      /**
       * A list of all available fonts.
       */
      std::vector<std::string> available_fonts() const;

     private:
      mutable ::krpc::Connection _connection;
    };

    /**
     * Binds the static methods of Drawing::Text to a connection.
     * @param connection The connection the methods are called on.
     * @return The bound methods.
     */
    static Bound bind(const ::krpc::Connection& connection);
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::Drawing::MapMarkerIcon& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::Drawing::MapMarkerIcon& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::Drawing::MapMarkerIcon>(x);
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

inline Drawing::Drawing(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline Drawing::Arc Drawing::add_arc(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, std::tuple<double, double, double> start_direction, double angle, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(7);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(normal));
  _args.push_back(encoder::encode_arg(start_direction));
  _args.push_back(encoder::encode_arg(angle));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddArc", _args, ::krpc::Connection::Returns::value);
  Drawing::Arc _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<Drawing::Line> Drawing::add_axes(SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddAxes", _args, ::krpc::Connection::Returns::value);
  std::vector<Drawing::Line> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Box Drawing::add_box(std::tuple<double, double, double> center, std::tuple<double, double, double> size, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double, double> rotation = std::tuple<double, double, double, double>{0.0, 0.0, 0.0, 1.0}, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(size));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(rotation));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddBox", _args, ::krpc::Connection::Returns::value);
  Drawing::Box _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Circle Drawing::add_circle(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(normal));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddCircle", _args, ::krpc::Connection::Returns::value);
  Drawing::Circle _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Line Drawing::add_direction(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddDirection", _args, ::krpc::Connection::Returns::value);
  Drawing::Line _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Line Drawing::add_direction_from_com(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddDirectionFromCom", _args, ::krpc::Connection::Returns::value);
  Drawing::Line _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Image Drawing::add_image(std::string data) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(data));
  auto _data = this->_connection.invoke("Drawing", "AddImage", _args, ::krpc::Connection::Returns::value);
  Drawing::Image _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Line Drawing::add_line(std::tuple<double, double, double> start, std::tuple<double, double, double> end, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(start));
  _args.push_back(encoder::encode_arg(end));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddLine", _args, ::krpc::Connection::Returns::value);
  Drawing::Line _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::MapMarker Drawing::add_map_marker(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, Drawing::MapMarkerIcon icon = Drawing::MapMarkerIcon::generic, std::string caption = "", bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(icon));
  _args.push_back(encoder::encode_arg(caption));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddMapMarker", _args, ::krpc::Connection::Returns::value);
  Drawing::MapMarker _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::NavballMarker Drawing::add_navball_marker(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddNavballMarker", _args, ::krpc::Connection::Returns::value);
  Drawing::NavballMarker _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::OrbitPath Drawing::add_orbit(SpaceCenter::Orbit orbit, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(orbit));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddOrbit", _args, ::krpc::Connection::Returns::value);
  Drawing::OrbitPath _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Point Drawing::add_point(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddPoint", _args, ::krpc::Connection::Returns::value);
  Drawing::Point _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Polygon Drawing::add_polygon(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vertices));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddPolygon", _args, ::krpc::Connection::Returns::value);
  Drawing::Polygon _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Polyline Drawing::add_polyline(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vertices));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddPolyline", _args, ::krpc::Connection::Returns::value);
  Drawing::Polyline _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Sphere Drawing::add_sphere(std::tuple<double, double, double> center, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddSphere", _args, ::krpc::Connection::Returns::value);
  Drawing::Sphere _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Drawing::Text Drawing::add_text(std::string text, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::tuple<double, double, double, double> rotation, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(text));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(rotation));
  _args.push_back(encoder::encode_arg(visible));
  auto _data = this->_connection.invoke("Drawing", "AddText", _args, ::krpc::Connection::Returns::value);
  Drawing::Text _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::clear(bool client_only = false) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(client_only));
  this->_connection.invoke("Drawing", "Clear", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<Drawing::Arc> Drawing::add_arc_stream(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, std::tuple<double, double, double> start_direction, double angle, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(7);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(normal));
  _args.push_back(encoder::encode_arg(start_direction));
  _args.push_back(encoder::encode_arg(angle));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Arc>(this->_connection, this->_connection.build_call("Drawing", "AddArc", _args));
}

inline ::krpc::Stream<std::vector<Drawing::Line>> Drawing::add_axes_stream(SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<std::vector<Drawing::Line>>(this->_connection, this->_connection.build_call("Drawing", "AddAxes", _args));
}

inline ::krpc::Stream<Drawing::Box> Drawing::add_box_stream(std::tuple<double, double, double> center, std::tuple<double, double, double> size, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double, double> rotation = std::tuple<double, double, double, double>{0.0, 0.0, 0.0, 1.0}, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(size));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(rotation));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Box>(this->_connection, this->_connection.build_call("Drawing", "AddBox", _args));
}

inline ::krpc::Stream<Drawing::Circle> Drawing::add_circle_stream(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(normal));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Circle>(this->_connection, this->_connection.build_call("Drawing", "AddCircle", _args));
}

inline ::krpc::Stream<Drawing::Line> Drawing::add_direction_stream(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Line>(this->_connection, this->_connection.build_call("Drawing", "AddDirection", _args));
}

inline ::krpc::Stream<Drawing::Line> Drawing::add_direction_from_com_stream(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Line>(this->_connection, this->_connection.build_call("Drawing", "AddDirectionFromCom", _args));
}

inline ::krpc::Stream<Drawing::Image> Drawing::add_image_stream(std::string data) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(data));
  return ::krpc::Stream<Drawing::Image>(this->_connection, this->_connection.build_call("Drawing", "AddImage", _args));
}

inline ::krpc::Stream<Drawing::Line> Drawing::add_line_stream(std::tuple<double, double, double> start, std::tuple<double, double, double> end, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(start));
  _args.push_back(encoder::encode_arg(end));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Line>(this->_connection, this->_connection.build_call("Drawing", "AddLine", _args));
}

inline ::krpc::Stream<Drawing::MapMarker> Drawing::add_map_marker_stream(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, Drawing::MapMarkerIcon icon = Drawing::MapMarkerIcon::generic, std::string caption = "", bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(icon));
  _args.push_back(encoder::encode_arg(caption));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::MapMarker>(this->_connection, this->_connection.build_call("Drawing", "AddMapMarker", _args));
}

inline ::krpc::Stream<Drawing::NavballMarker> Drawing::add_navball_marker_stream(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::NavballMarker>(this->_connection, this->_connection.build_call("Drawing", "AddNavballMarker", _args));
}

inline ::krpc::Stream<Drawing::OrbitPath> Drawing::add_orbit_stream(SpaceCenter::Orbit orbit, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(orbit));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::OrbitPath>(this->_connection, this->_connection.build_call("Drawing", "AddOrbit", _args));
}

inline ::krpc::Stream<Drawing::Point> Drawing::add_point_stream(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Point>(this->_connection, this->_connection.build_call("Drawing", "AddPoint", _args));
}

inline ::krpc::Stream<Drawing::Polygon> Drawing::add_polygon_stream(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vertices));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Polygon>(this->_connection, this->_connection.build_call("Drawing", "AddPolygon", _args));
}

inline ::krpc::Stream<Drawing::Polyline> Drawing::add_polyline_stream(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vertices));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Polyline>(this->_connection, this->_connection.build_call("Drawing", "AddPolyline", _args));
}

inline ::krpc::Stream<Drawing::Sphere> Drawing::add_sphere_stream(std::tuple<double, double, double> center, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Sphere>(this->_connection, this->_connection.build_call("Drawing", "AddSphere", _args));
}

inline ::krpc::Stream<Drawing::Text> Drawing::add_text_stream(std::string text, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::tuple<double, double, double, double> rotation, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(text));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(rotation));
  _args.push_back(encoder::encode_arg(visible));
  return ::krpc::Stream<Drawing::Text>(this->_connection, this->_connection.build_call("Drawing", "AddText", _args));
}

inline ::krpc::Stream<void> Drawing::clear_stream(bool client_only = false) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(client_only));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Clear", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::add_arc_call(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, std::tuple<double, double, double> start_direction, double angle, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(7);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(normal));
  _args.push_back(encoder::encode_arg(start_direction));
  _args.push_back(encoder::encode_arg(angle));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddArc", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_axes_call(SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddAxes", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_box_call(std::tuple<double, double, double> center, std::tuple<double, double, double> size, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double, double> rotation = std::tuple<double, double, double, double>{0.0, 0.0, 0.0, 1.0}, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(size));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(rotation));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddBox", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_circle_call(std::tuple<double, double, double> center, std::tuple<double, double, double> normal, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(normal));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddCircle", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_direction_call(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddDirection", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_direction_from_com_call(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, float length = 1e+01f, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(length));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddDirectionFromCom", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_image_call(std::string data) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(data));
  return this->_connection.build_call("Drawing", "AddImage", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_line_call(std::tuple<double, double, double> start, std::tuple<double, double, double> end, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(start));
  _args.push_back(encoder::encode_arg(end));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddLine", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_map_marker_call(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, Drawing::MapMarkerIcon icon = Drawing::MapMarkerIcon::generic, std::string caption = "", bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(icon));
  _args.push_back(encoder::encode_arg(caption));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddMapMarker", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_navball_marker_call(std::tuple<double, double, double> direction, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddNavballMarker", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_orbit_call(SpaceCenter::Orbit orbit, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(orbit));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddOrbit", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_point_call(std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddPoint", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_polygon_call(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vertices));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddPolygon", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_polyline_call(std::vector<std::tuple<double, double, double> > vertices, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(vertices));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddPolyline", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_sphere_call(std::tuple<double, double, double> center, double radius, SpaceCenter::ReferenceFrame reference_frame, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(center));
  _args.push_back(encoder::encode_arg(radius));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddSphere", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_text_call(std::string text, SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::tuple<double, double, double, double> rotation, bool visible = true) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(text));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(rotation));
  _args.push_back(encoder::encode_arg(visible));
  return this->_connection.build_call("Drawing", "AddText", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::clear_call(bool client_only = false) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(client_only));
  return this->_connection.build_call("Drawing", "Clear", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::add_arc_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddArc");
}

inline ::krpc::schema::ProcedureCall Drawing::add_axes_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddAxes");
}

inline ::krpc::schema::ProcedureCall Drawing::add_box_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddBox");
}

inline ::krpc::schema::ProcedureCall Drawing::add_circle_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddCircle");
}

inline ::krpc::schema::ProcedureCall Drawing::add_direction_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddDirection");
}

inline ::krpc::schema::ProcedureCall Drawing::add_direction_from_com_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddDirectionFromCom");
}

inline ::krpc::schema::ProcedureCall Drawing::add_image_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddImage");
}

inline ::krpc::schema::ProcedureCall Drawing::add_line_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddLine");
}

inline ::krpc::schema::ProcedureCall Drawing::add_map_marker_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddMapMarker");
}

inline ::krpc::schema::ProcedureCall Drawing::add_navball_marker_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddNavballMarker");
}

inline ::krpc::schema::ProcedureCall Drawing::add_orbit_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddOrbit");
}

inline ::krpc::schema::ProcedureCall Drawing::add_point_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddPoint");
}

inline ::krpc::schema::ProcedureCall Drawing::add_polygon_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddPolygon");
}

inline ::krpc::schema::ProcedureCall Drawing::add_polyline_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddPolyline");
}

inline ::krpc::schema::ProcedureCall Drawing::add_sphere_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddSphere");
}

inline ::krpc::schema::ProcedureCall Drawing::add_text_call_template() {
  return ::krpc::Connection::build_call("Drawing", "AddText");
}

inline ::krpc::schema::ProcedureCall Drawing::clear_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Clear");
}

inline Drawing::Arc::Arc():
  RemoteObject("Drawing::Arc") {}

inline Drawing::Arc::Arc(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Arc", id) {}

inline void Drawing::Arc::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Arc_Remove", _args, ::krpc::Connection::Returns::value);
}

inline double Drawing::Arc::angle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Angle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_angle(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Angle", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Arc::arrow_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_ArrowSize", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_arrow_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_ArrowSize", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Arc::center() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Center", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_center(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Center", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Arc::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<StdLib::ColorRGB> Drawing::Arc::colors() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Colors", _args, ::krpc::Connection::Returns::value);
  std::vector<StdLib::ColorRGB> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_colors(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Colors", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Arc::dashed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Dashed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_dashed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Dashed", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Arc::end_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_EndArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_end_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_EndArrow", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Arc::label() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Label", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_label(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Label", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Arc::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Arc::normal() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Normal", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_normal(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Normal", _args, ::krpc::Connection::Returns::value);
}

inline double Drawing::Arc::radius() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Radius", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_radius(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Radius", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Arc::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Arc::start_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_StartArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_start_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_StartArrow", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Arc::start_direction() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_StartDirection", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_start_direction(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_StartDirection", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Arc::thickness() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Thickness", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_thickness(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Thickness", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Arc::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Arc_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Arc::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Arc_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::Arc::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Arc_Remove", _args));
}

inline ::krpc::Stream<double> Drawing::Arc::angle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Angle", _args));
}

inline ::krpc::Stream<float> Drawing::Arc::arrow_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_ArrowSize", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Arc::center_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Center", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Arc::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Color", _args));
}

inline ::krpc::Stream<std::vector<StdLib::ColorRGB>> Drawing::Arc::colors_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<StdLib::ColorRGB>>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Colors", _args));
}

inline ::krpc::Stream<bool> Drawing::Arc::dashed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Dashed", _args));
}

inline ::krpc::Stream<bool> Drawing::Arc::end_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_EndArrow", _args));
}

inline ::krpc::Stream<std::string> Drawing::Arc::label_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Label", _args));
}

inline ::krpc::Stream<std::string> Drawing::Arc::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Material", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Arc::normal_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Normal", _args));
}

inline ::krpc::Stream<double> Drawing::Arc::radius_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Radius", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Arc::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<bool> Drawing::Arc::start_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_StartArrow", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Arc::start_direction_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_StartDirection", _args));
}

inline ::krpc::Stream<float> Drawing::Arc::thickness_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Thickness", _args));
}

inline ::krpc::Stream<bool> Drawing::Arc::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Arc_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::angle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Angle", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_angle_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Angle", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::arrow_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_arrow_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::center_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Center", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_center_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Center", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::colors_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_colors_call(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::dashed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_dashed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::end_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_end_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::label_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_label_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::normal_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Normal", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_normal_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Normal", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::radius_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Radius", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_radius_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Radius", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::start_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_start_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::start_direction_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_StartDirection", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_start_direction_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_StartDirection", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::thickness_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_thickness_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Arc_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Arc_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::angle_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Angle");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_angle_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Angle");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::center_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Center");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_center_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Center");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::normal_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Normal");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_normal_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Normal");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::radius_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Radius");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_radius_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Radius");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::start_direction_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_StartDirection");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_start_direction_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_StartDirection");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Arc::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Arc_set_Visible");
}

inline Drawing::Box::Box():
  RemoteObject("Drawing::Box") {}

inline Drawing::Box::Box(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Box", id) {}

inline void Drawing::Box::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Box_Remove", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Box::center() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Box_get_Center", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Box::set_center(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Box_set_Center", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Box::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Box_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Box::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Box_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Box::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Box_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Box::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Box_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Box::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Box_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Box::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Box_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double, double> Drawing::Box::rotation() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Box_get_Rotation", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Box::set_rotation(std::tuple<double, double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Box_set_Rotation", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Box::size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Box_get_Size", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Box::set_size(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Box_set_Size", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Box::thickness() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Box_get_Thickness", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Box::set_thickness(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Box_set_Thickness", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Box::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Box_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Box::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Box_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::Box::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Box_Remove", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Box::center_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Box_get_Center", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Box::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Box_get_Color", _args));
}

inline ::krpc::Stream<std::string> Drawing::Box::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Box_get_Material", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Box::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Box_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> Drawing::Box::rotation_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Box_get_Rotation", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Box::size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Box_get_Size", _args));
}

inline ::krpc::Stream<float> Drawing::Box::thickness_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Box_get_Thickness", _args));
}

inline ::krpc::Stream<bool> Drawing::Box::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Box_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Box::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::center_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_get_Center", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_center_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Box_set_Center", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Box_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Box_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Box_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::rotation_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_get_Rotation", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_rotation_call(std::tuple<double, double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Box_set_Rotation", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_get_Size", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_size_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Box_set_Size", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::thickness_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_get_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_thickness_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Box_set_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Box_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Box_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Box::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::center_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_get_Center");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_center_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_set_Center");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::rotation_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_get_Rotation");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_rotation_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_set_Rotation");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_get_Size");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_set_Size");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_get_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_set_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Box::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Box_set_Visible");
}

inline Drawing::Circle::Circle():
  RemoteObject("Drawing::Circle") {}

inline Drawing::Circle::Circle(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Circle", id) {}

inline void Drawing::Circle::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Circle_Remove", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Circle::arrow_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_ArrowSize", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_arrow_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_ArrowSize", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Circle::center() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Center", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_center(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Center", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Circle::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<StdLib::ColorRGB> Drawing::Circle::colors() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Colors", _args, ::krpc::Connection::Returns::value);
  std::vector<StdLib::ColorRGB> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_colors(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Colors", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Circle::dashed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Dashed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_dashed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Dashed", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Circle::end_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_EndArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_end_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_EndArrow", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Circle::label() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Label", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_label(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Label", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Circle::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Circle::normal() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Normal", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_normal(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Normal", _args, ::krpc::Connection::Returns::value);
}

inline double Drawing::Circle::radius() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Radius", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_radius(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Radius", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Circle::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Circle::start_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_StartArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_start_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_StartArrow", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Circle::thickness() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Thickness", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_thickness(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Thickness", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Circle::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Circle_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Circle::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Circle_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::Circle::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Circle_Remove", _args));
}

inline ::krpc::Stream<float> Drawing::Circle::arrow_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_ArrowSize", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Circle::center_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Center", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Circle::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Color", _args));
}

inline ::krpc::Stream<std::vector<StdLib::ColorRGB>> Drawing::Circle::colors_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<StdLib::ColorRGB>>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Colors", _args));
}

inline ::krpc::Stream<bool> Drawing::Circle::dashed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Dashed", _args));
}

inline ::krpc::Stream<bool> Drawing::Circle::end_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_EndArrow", _args));
}

inline ::krpc::Stream<std::string> Drawing::Circle::label_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Label", _args));
}

inline ::krpc::Stream<std::string> Drawing::Circle::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Material", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Circle::normal_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Normal", _args));
}

inline ::krpc::Stream<double> Drawing::Circle::radius_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Radius", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Circle::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<bool> Drawing::Circle::start_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_StartArrow", _args));
}

inline ::krpc::Stream<float> Drawing::Circle::thickness_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Thickness", _args));
}

inline ::krpc::Stream<bool> Drawing::Circle::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Circle_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::arrow_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_arrow_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::center_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Center", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_center_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Center", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::colors_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_colors_call(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::dashed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_dashed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::end_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_end_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::label_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_label_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::normal_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Normal", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_normal_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Normal", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::radius_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Radius", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_radius_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Radius", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::start_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_start_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::thickness_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_thickness_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Circle_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Circle_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::center_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Center");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_center_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Center");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::normal_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Normal");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_normal_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Normal");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::radius_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Radius");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_radius_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Radius");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Circle::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Circle_set_Visible");
}

inline Drawing::Image::Image():
  RemoteObject("Drawing::Image") {}

inline Drawing::Image::Image(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Image", id) {}

inline void Drawing::Image::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Image_Remove", _args, ::krpc::Connection::Returns::value);
}

inline int32_t Drawing::Image::height() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Image_get_Height", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t Drawing::Image::width() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Image_get_Width", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<void> Drawing::Image::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Image_Remove", _args));
}

inline ::krpc::Stream<int32_t> Drawing::Image::height_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("Drawing", "Image_get_Height", _args));
}

inline ::krpc::Stream<int32_t> Drawing::Image::width_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("Drawing", "Image_get_Width", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Image::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Image_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Image::height_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Image_get_Height", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Image::width_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Image_get_Width", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Image::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Image_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Image::height_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Image_get_Height");
}

inline ::krpc::schema::ProcedureCall Drawing::Image::width_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Image_get_Width");
}

inline Drawing::Line::Line():
  RemoteObject("Drawing::Line") {}

inline Drawing::Line::Line(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Line", id) {}

inline void Drawing::Line::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Line_Remove", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Line::arrow_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_ArrowSize", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_arrow_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_ArrowSize", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Line::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<StdLib::ColorRGB> Drawing::Line::colors() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_Colors", _args, ::krpc::Connection::Returns::value);
  std::vector<StdLib::ColorRGB> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_colors(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_Colors", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Line::dashed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_Dashed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_dashed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_Dashed", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Line::end() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_End", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_end(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_End", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Line::end_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_EndArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_end_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_EndArrow", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Line::label() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_Label", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_label(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_Label", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Line::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Line::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Line::start() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_Start", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_start(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_Start", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Line::start_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_StartArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_start_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_StartArrow", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Line::thickness() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_Thickness", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_thickness(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_Thickness", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Line::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Line_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Line::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Line_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::Line::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Line_Remove", _args));
}

inline ::krpc::Stream<float> Drawing::Line::arrow_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Line_get_ArrowSize", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Line::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Line_get_Color", _args));
}

inline ::krpc::Stream<std::vector<StdLib::ColorRGB>> Drawing::Line::colors_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<StdLib::ColorRGB>>(this->_connection, this->_connection.build_call("Drawing", "Line_get_Colors", _args));
}

inline ::krpc::Stream<bool> Drawing::Line::dashed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Line_get_Dashed", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Line::end_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Line_get_End", _args));
}

inline ::krpc::Stream<bool> Drawing::Line::end_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Line_get_EndArrow", _args));
}

inline ::krpc::Stream<std::string> Drawing::Line::label_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Line_get_Label", _args));
}

inline ::krpc::Stream<std::string> Drawing::Line::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Line_get_Material", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Line::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Line_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Line::start_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Line_get_Start", _args));
}

inline ::krpc::Stream<bool> Drawing::Line::start_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Line_get_StartArrow", _args));
}

inline ::krpc::Stream<float> Drawing::Line::thickness_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Line_get_Thickness", _args));
}

inline ::krpc::Stream<bool> Drawing::Line::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Line_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Line::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::arrow_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_arrow_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::colors_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_colors_call(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::dashed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_dashed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::end_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_End", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_end_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_End", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::end_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_end_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::label_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_label_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::start_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_Start", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_start_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_Start", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::start_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_start_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::thickness_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_thickness_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Line_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Line_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Line::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::end_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_End");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_end_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_End");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::start_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_Start");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_start_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_Start");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Line::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Line_set_Visible");
}

inline Drawing::MapMarker::MapMarker():
  RemoteObject("Drawing::MapMarker") {}

inline Drawing::MapMarker::MapMarker(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::MapMarker", id) {}

inline void Drawing::MapMarker::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "MapMarker_Remove", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::MapMarker::caption() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "MapMarker_get_Caption", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::MapMarker::set_caption(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "MapMarker_set_Caption", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::MapMarker::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "MapMarker_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::MapMarker::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "MapMarker_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline Drawing::MapMarkerIcon Drawing::MapMarker::icon() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "MapMarker_get_Icon", _args, ::krpc::Connection::Returns::value);
  Drawing::MapMarkerIcon _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::MapMarker::set_icon(Drawing::MapMarkerIcon value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "MapMarker_set_Icon", _args, ::krpc::Connection::Returns::value);
}

inline std::optional<Drawing::Image> Drawing::MapMarker::image() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "MapMarker_get_Image", _args, ::krpc::Connection::Returns::value);
  std::optional<Drawing::Image> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::MapMarker::set_image(std::optional<Drawing::Image> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "MapMarker_set_Image", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::MapMarker::position() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "MapMarker_get_Position", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::MapMarker::set_position(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "MapMarker_set_Position", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::MapMarker::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "MapMarker_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::MapMarker::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "MapMarker_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::MapMarker::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "MapMarker_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::MapMarker::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "MapMarker_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::MapMarker::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "MapMarker_Remove", _args));
}

inline ::krpc::Stream<std::string> Drawing::MapMarker::caption_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "MapMarker_get_Caption", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::MapMarker::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "MapMarker_get_Color", _args));
}

inline ::krpc::Stream<Drawing::MapMarkerIcon> Drawing::MapMarker::icon_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<Drawing::MapMarkerIcon>(this->_connection, this->_connection.build_call("Drawing", "MapMarker_get_Icon", _args));
}

inline ::krpc::Stream<std::optional<Drawing::Image>> Drawing::MapMarker::image_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::optional<Drawing::Image>>(this->_connection, this->_connection.build_call("Drawing", "MapMarker_get_Image", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::MapMarker::position_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "MapMarker_get_Position", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::MapMarker::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "MapMarker_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<bool> Drawing::MapMarker::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "MapMarker_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "MapMarker_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::caption_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "MapMarker_get_Caption", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_caption_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "MapMarker_set_Caption", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "MapMarker_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "MapMarker_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::icon_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "MapMarker_get_Icon", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_icon_call(Drawing::MapMarkerIcon value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "MapMarker_set_Icon", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::image_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "MapMarker_get_Image", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_image_call(std::optional<Drawing::Image> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "MapMarker_set_Image", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::position_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "MapMarker_get_Position", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_position_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "MapMarker_set_Position", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "MapMarker_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "MapMarker_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "MapMarker_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "MapMarker_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::caption_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_get_Caption");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_caption_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_set_Caption");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::icon_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_get_Icon");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_icon_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_set_Icon");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::image_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_get_Image");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_image_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_set_Image");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::position_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_get_Position");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_position_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_set_Position");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::MapMarker::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "MapMarker_set_Visible");
}

inline Drawing::NavballMarker::NavballMarker():
  RemoteObject("Drawing::NavballMarker") {}

inline Drawing::NavballMarker::NavballMarker(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::NavballMarker", id) {}

inline void Drawing::NavballMarker::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "NavballMarker_Remove", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::NavballMarker::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "NavballMarker_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::NavballMarker::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "NavballMarker_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::NavballMarker::direction() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "NavballMarker_get_Direction", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::NavballMarker::set_direction(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "NavballMarker_set_Direction", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::NavballMarker::icon() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "NavballMarker_get_Icon", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::NavballMarker::set_icon(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "NavballMarker_set_Icon", _args, ::krpc::Connection::Returns::value);
}

inline std::optional<Drawing::Image> Drawing::NavballMarker::image() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "NavballMarker_get_Image", _args, ::krpc::Connection::Returns::value);
  std::optional<Drawing::Image> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::NavballMarker::set_image(std::optional<Drawing::Image> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "NavballMarker_set_Image", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::NavballMarker::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "NavballMarker_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::NavballMarker::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "NavballMarker_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::NavballMarker::size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "NavballMarker_get_Size", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::NavballMarker::set_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "NavballMarker_set_Size", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::NavballMarker::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "NavballMarker_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::NavballMarker::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "NavballMarker_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<std::string> Drawing::NavballMarker::available_icons(::krpc::Connection& _connection) {
  auto _data = _connection.invoke("Drawing", "NavballMarker_static_AvailableIcons", {}, ::krpc::Connection::Returns::value);
    std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &_connection);
  return _result;
}

inline ::krpc::Stream<void> Drawing::NavballMarker::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "NavballMarker_Remove", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::NavballMarker::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "NavballMarker_get_Color", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::NavballMarker::direction_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "NavballMarker_get_Direction", _args));
}

inline ::krpc::Stream<std::string> Drawing::NavballMarker::icon_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "NavballMarker_get_Icon", _args));
}

inline ::krpc::Stream<std::optional<Drawing::Image>> Drawing::NavballMarker::image_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::optional<Drawing::Image>>(this->_connection, this->_connection.build_call("Drawing", "NavballMarker_get_Image", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::NavballMarker::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "NavballMarker_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<float> Drawing::NavballMarker::size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "NavballMarker_get_Size", _args));
}

inline ::krpc::Stream<bool> Drawing::NavballMarker::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "NavballMarker_get_Visible", _args));
}

inline ::krpc::Stream<std::vector<std::string>> Drawing::NavballMarker::available_icons_stream(::krpc::Connection& _connection) {
  return ::krpc::Stream<std::vector<std::string>>(_connection, _connection.build_call("Drawing", "NavballMarker_static_AvailableIcons"));
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "NavballMarker_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "NavballMarker_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "NavballMarker_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::direction_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "NavballMarker_get_Direction", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_direction_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "NavballMarker_set_Direction", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::icon_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "NavballMarker_get_Icon", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_icon_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "NavballMarker_set_Icon", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::image_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "NavballMarker_get_Image", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_image_call(std::optional<Drawing::Image> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "NavballMarker_set_Image", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "NavballMarker_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "NavballMarker_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "NavballMarker_get_Size", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "NavballMarker_set_Size", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "NavballMarker_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "NavballMarker_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::available_icons_call(::krpc::Connection& _connection) {
  return _connection.build_call("Drawing", "NavballMarker_static_AvailableIcons");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::available_icons_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_static_AvailableIcons");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::direction_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_get_Direction");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_direction_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_set_Direction");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::icon_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_get_Icon");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_icon_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_set_Icon");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::image_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_get_Image");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_image_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_set_Image");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_get_Size");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_set_Size");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::NavballMarker::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "NavballMarker_set_Visible");
}

inline Drawing::NavballMarker::Bound::Bound(const ::krpc::Connection& connection):
  _connection(connection) {}

inline std::vector<std::string> Drawing::NavballMarker::Bound::available_icons() const {
  return Drawing::NavballMarker::available_icons(_connection);
}

inline Drawing::NavballMarker::Bound Drawing::NavballMarker::bind(const ::krpc::Connection& connection) {
  return Bound(connection);
}

inline Drawing::OrbitPath::OrbitPath():
  RemoteObject("Drawing::OrbitPath") {}

inline Drawing::OrbitPath::OrbitPath(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::OrbitPath", id) {}

inline void Drawing::OrbitPath::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "OrbitPath_Remove", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::OrbitPath::arrow_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_ArrowSize", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_arrow_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_ArrowSize", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::OrbitPath::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<StdLib::ColorRGB> Drawing::OrbitPath::colors() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_Colors", _args, ::krpc::Connection::Returns::value);
  std::vector<StdLib::ColorRGB> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_colors(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_Colors", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::OrbitPath::dashed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_Dashed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_dashed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_Dashed", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::OrbitPath::end_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_EndArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_end_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_EndArrow", _args, ::krpc::Connection::Returns::value);
}

inline double Drawing::OrbitPath::end_true_anomaly() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_EndTrueAnomaly", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_end_true_anomaly(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_EndTrueAnomaly", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::OrbitPath::label() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_Label", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_label(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_Label", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::OrbitPath::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::Orbit Drawing::OrbitPath::orbit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_Orbit", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Orbit _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_orbit(SpaceCenter::Orbit value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_Orbit", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::OrbitPath::start_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_StartArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_start_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_StartArrow", _args, ::krpc::Connection::Returns::value);
}

inline double Drawing::OrbitPath::start_true_anomaly() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_StartTrueAnomaly", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_start_true_anomaly(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_StartTrueAnomaly", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::OrbitPath::thickness() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_Thickness", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_thickness(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_Thickness", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::OrbitPath::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::OrbitPath::whole_orbit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "OrbitPath_get_WholeOrbit", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::OrbitPath::set_whole_orbit(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "OrbitPath_set_WholeOrbit", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::OrbitPath::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_Remove", _args));
}

inline ::krpc::Stream<float> Drawing::OrbitPath::arrow_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_ArrowSize", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::OrbitPath::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_Color", _args));
}

inline ::krpc::Stream<std::vector<StdLib::ColorRGB>> Drawing::OrbitPath::colors_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<StdLib::ColorRGB>>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_Colors", _args));
}

inline ::krpc::Stream<bool> Drawing::OrbitPath::dashed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_Dashed", _args));
}

inline ::krpc::Stream<bool> Drawing::OrbitPath::end_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_EndArrow", _args));
}

inline ::krpc::Stream<double> Drawing::OrbitPath::end_true_anomaly_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_EndTrueAnomaly", _args));
}

inline ::krpc::Stream<std::string> Drawing::OrbitPath::label_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_Label", _args));
}

inline ::krpc::Stream<std::string> Drawing::OrbitPath::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_Material", _args));
}

inline ::krpc::Stream<SpaceCenter::Orbit> Drawing::OrbitPath::orbit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Orbit>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_Orbit", _args));
}

inline ::krpc::Stream<bool> Drawing::OrbitPath::start_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_StartArrow", _args));
}

inline ::krpc::Stream<double> Drawing::OrbitPath::start_true_anomaly_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_StartTrueAnomaly", _args));
}

inline ::krpc::Stream<float> Drawing::OrbitPath::thickness_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_Thickness", _args));
}

inline ::krpc::Stream<bool> Drawing::OrbitPath::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_Visible", _args));
}

inline ::krpc::Stream<bool> Drawing::OrbitPath::whole_orbit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "OrbitPath_get_WholeOrbit", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::arrow_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_arrow_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::colors_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_colors_call(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::dashed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_dashed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::end_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_end_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::end_true_anomaly_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_EndTrueAnomaly", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_end_true_anomaly_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_EndTrueAnomaly", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::label_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_label_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::orbit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_Orbit", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_orbit_call(SpaceCenter::Orbit value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_Orbit", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::start_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_start_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::start_true_anomaly_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_StartTrueAnomaly", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_start_true_anomaly_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_StartTrueAnomaly", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::thickness_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_thickness_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::whole_orbit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "OrbitPath_get_WholeOrbit", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_whole_orbit_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "OrbitPath_set_WholeOrbit", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::end_true_anomaly_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_EndTrueAnomaly");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_end_true_anomaly_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_EndTrueAnomaly");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::orbit_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_Orbit");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_orbit_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_Orbit");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::start_true_anomaly_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_StartTrueAnomaly");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_start_true_anomaly_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_StartTrueAnomaly");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::whole_orbit_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_get_WholeOrbit");
}

inline ::krpc::schema::ProcedureCall Drawing::OrbitPath::set_whole_orbit_call_template() {
  return ::krpc::Connection::build_call("Drawing", "OrbitPath_set_WholeOrbit");
}

inline Drawing::Point::Point():
  RemoteObject("Drawing::Point") {}

inline Drawing::Point::Point(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Point", id) {}

inline void Drawing::Point::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Point_Remove", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Point::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Point_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Point::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Point_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Point::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Point_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Point::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Point_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Point::position() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Point_get_Position", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Point::set_position(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Point_set_Position", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Point::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Point_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Point::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Point_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Point::size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Point_get_Size", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Point::set_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Point_set_Size", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Point::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Point_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Point::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Point_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::Point::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Point_Remove", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Point::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Point_get_Color", _args));
}

inline ::krpc::Stream<std::string> Drawing::Point::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Point_get_Material", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Point::position_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Point_get_Position", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Point::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Point_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<float> Drawing::Point::size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Point_get_Size", _args));
}

inline ::krpc::Stream<bool> Drawing::Point::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Point_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Point::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Point_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Point_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Point_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Point_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Point_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::position_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Point_get_Position", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_position_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Point_set_Position", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Point_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Point_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Point_get_Size", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Point_set_Size", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Point_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Point_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Point::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::position_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_get_Position");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_position_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_set_Position");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_get_Size");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_set_Size");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Point::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Point_set_Visible");
}

inline Drawing::Polygon::Polygon():
  RemoteObject("Drawing::Polygon") {}

inline Drawing::Polygon::Polygon(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Polygon", id) {}

inline void Drawing::Polygon::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Polygon_Remove", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Polygon::arrow_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_ArrowSize", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_arrow_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_ArrowSize", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Polygon::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<StdLib::ColorRGB> Drawing::Polygon::colors() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_Colors", _args, ::krpc::Connection::Returns::value);
  std::vector<StdLib::ColorRGB> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_colors(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_Colors", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Polygon::dashed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_Dashed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_dashed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_Dashed", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Polygon::end_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_EndArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_end_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_EndArrow", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Polygon::label() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_Label", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_label(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_Label", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Polygon::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Polygon::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Polygon::start_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_StartArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_start_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_StartArrow", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Polygon::thickness() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_Thickness", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_thickness(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_Thickness", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<std::tuple<double, double, double> > Drawing::Polygon::vertices() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_Vertices", _args, ::krpc::Connection::Returns::value);
  std::vector<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_vertices(std::vector<std::tuple<double, double, double> > value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_Vertices", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Polygon::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polygon_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polygon::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polygon_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::Polygon::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Polygon_Remove", _args));
}

inline ::krpc::Stream<float> Drawing::Polygon::arrow_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_ArrowSize", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Polygon::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_Color", _args));
}

inline ::krpc::Stream<std::vector<StdLib::ColorRGB>> Drawing::Polygon::colors_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<StdLib::ColorRGB>>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_Colors", _args));
}

inline ::krpc::Stream<bool> Drawing::Polygon::dashed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_Dashed", _args));
}

inline ::krpc::Stream<bool> Drawing::Polygon::end_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_EndArrow", _args));
}

inline ::krpc::Stream<std::string> Drawing::Polygon::label_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_Label", _args));
}

inline ::krpc::Stream<std::string> Drawing::Polygon::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_Material", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Polygon::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<bool> Drawing::Polygon::start_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_StartArrow", _args));
}

inline ::krpc::Stream<float> Drawing::Polygon::thickness_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_Thickness", _args));
}

inline ::krpc::Stream<std::vector<std::tuple<double, double, double> >> Drawing::Polygon::vertices_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_Vertices", _args));
}

inline ::krpc::Stream<bool> Drawing::Polygon::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Polygon_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::arrow_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_arrow_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::colors_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_colors_call(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::dashed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_dashed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::end_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_end_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::label_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_label_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::start_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_start_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::thickness_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_thickness_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::vertices_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_Vertices", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_vertices_call(std::vector<std::tuple<double, double, double> > value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_Vertices", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polygon_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polygon_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::vertices_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_Vertices");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_vertices_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_Vertices");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Polygon::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polygon_set_Visible");
}

inline Drawing::Polyline::Polyline():
  RemoteObject("Drawing::Polyline") {}

inline Drawing::Polyline::Polyline(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Polyline", id) {}

inline void Drawing::Polyline::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Polyline_Remove", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Polyline::arrow_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_ArrowSize", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_arrow_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_ArrowSize", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Polyline::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<StdLib::ColorRGB> Drawing::Polyline::colors() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_Colors", _args, ::krpc::Connection::Returns::value);
  std::vector<StdLib::ColorRGB> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_colors(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_Colors", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Polyline::dashed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_Dashed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_dashed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_Dashed", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Polyline::end_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_EndArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_end_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_EndArrow", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Polyline::label() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_Label", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_label(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_Label", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Polyline::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Polyline::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Polyline::start_arrow() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_StartArrow", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_start_arrow(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_StartArrow", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Polyline::thickness() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_Thickness", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_thickness(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_Thickness", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<std::tuple<double, double, double> > Drawing::Polyline::vertices() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_Vertices", _args, ::krpc::Connection::Returns::value);
  std::vector<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_vertices(std::vector<std::tuple<double, double, double> > value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_Vertices", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Polyline::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Polyline_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Polyline::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Polyline_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::Polyline::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Polyline_Remove", _args));
}

inline ::krpc::Stream<float> Drawing::Polyline::arrow_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_ArrowSize", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Polyline::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_Color", _args));
}

inline ::krpc::Stream<std::vector<StdLib::ColorRGB>> Drawing::Polyline::colors_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<StdLib::ColorRGB>>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_Colors", _args));
}

inline ::krpc::Stream<bool> Drawing::Polyline::dashed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_Dashed", _args));
}

inline ::krpc::Stream<bool> Drawing::Polyline::end_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_EndArrow", _args));
}

inline ::krpc::Stream<std::string> Drawing::Polyline::label_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_Label", _args));
}

inline ::krpc::Stream<std::string> Drawing::Polyline::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_Material", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Polyline::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<bool> Drawing::Polyline::start_arrow_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_StartArrow", _args));
}

inline ::krpc::Stream<float> Drawing::Polyline::thickness_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_Thickness", _args));
}

inline ::krpc::Stream<std::vector<std::tuple<double, double, double> >> Drawing::Polyline::vertices_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_Vertices", _args));
}

inline ::krpc::Stream<bool> Drawing::Polyline::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Polyline_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::arrow_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_arrow_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_ArrowSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::colors_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_colors_call(std::vector<StdLib::ColorRGB> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_Colors", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::dashed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_dashed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_Dashed", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::end_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_end_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_EndArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::label_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_label_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_Label", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::start_arrow_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_start_arrow_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_StartArrow", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::thickness_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_thickness_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_Thickness", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::vertices_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_Vertices", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_vertices_call(std::vector<std::tuple<double, double, double> > value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_Vertices", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Polyline_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Polyline_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_arrow_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_ArrowSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_colors_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_Colors");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_dashed_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_Dashed");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_end_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_EndArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_label_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_Label");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_start_arrow_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_StartArrow");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_thickness_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_Thickness");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::vertices_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_Vertices");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_vertices_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_Vertices");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Polyline::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Polyline_set_Visible");
}

inline Drawing::Sphere::Sphere():
  RemoteObject("Drawing::Sphere") {}

inline Drawing::Sphere::Sphere(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Sphere", id) {}

inline void Drawing::Sphere::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Sphere_Remove", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Sphere::center() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Sphere_get_Center", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Sphere::set_center(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Sphere_set_Center", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Sphere::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Sphere_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Sphere::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Sphere_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Sphere::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Sphere_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Sphere::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Sphere_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline double Drawing::Sphere::radius() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Sphere_get_Radius", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Sphere::set_radius(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Sphere_set_Radius", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Sphere::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Sphere_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Sphere::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Sphere_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Sphere::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Sphere_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Sphere::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Sphere_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> Drawing::Sphere::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Sphere_Remove", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Sphere::center_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Sphere_get_Center", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Sphere::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Sphere_get_Color", _args));
}

inline ::krpc::Stream<std::string> Drawing::Sphere::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Sphere_get_Material", _args));
}

inline ::krpc::Stream<double> Drawing::Sphere::radius_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Drawing", "Sphere_get_Radius", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Sphere::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Sphere_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<bool> Drawing::Sphere::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Sphere_get_Visible", _args));
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Sphere_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::center_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Sphere_get_Center", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_center_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Sphere_set_Center", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Sphere_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Sphere_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Sphere_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Sphere_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::radius_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Sphere_get_Radius", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_radius_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Sphere_set_Radius", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Sphere_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Sphere_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Sphere_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Sphere_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::center_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_get_Center");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_center_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_set_Center");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::radius_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_get_Radius");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_radius_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_set_Radius");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Sphere::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Sphere_set_Visible");
}

inline Drawing::Text::Text():
  RemoteObject("Drawing::Text") {}

inline Drawing::Text::Text(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Drawing::Text", id) {}

inline void Drawing::Text::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("Drawing", "Text_Remove", _args, ::krpc::Connection::Returns::value);
}

inline UI::TextAlignment Drawing::Text::alignment() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Alignment", _args, ::krpc::Connection::Returns::value);
  UI::TextAlignment _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_alignment(UI::TextAlignment value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Alignment", _args, ::krpc::Connection::Returns::value);
}

inline UI::TextAnchor Drawing::Text::anchor() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Anchor", _args, ::krpc::Connection::Returns::value);
  UI::TextAnchor _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_anchor(UI::TextAnchor value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Anchor", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Text::character_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_CharacterSize", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_character_size(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_CharacterSize", _args, ::krpc::Connection::Returns::value);
}

inline StdLib::ColorRGB Drawing::Text::color() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Color", _args, ::krpc::Connection::Returns::value);
  StdLib::ColorRGB _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_color(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Color", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Text::content() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Content", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_content(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Content", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Text::face_camera() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_FaceCamera", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_face_camera(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_FaceCamera", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Text::font() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Font", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_font(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Font", _args, ::krpc::Connection::Returns::value);
}

inline float Drawing::Text::line_spacing() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_LineSpacing", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_line_spacing(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_LineSpacing", _args, ::krpc::Connection::Returns::value);
}

inline std::string Drawing::Text::material() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Material", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_material(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Material", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> Drawing::Text::position() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Position", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_position(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Position", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::ReferenceFrame Drawing::Text::reference_frame() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::ReferenceFrame _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_reference_frame(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_ReferenceFrame", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double, double> Drawing::Text::rotation() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Rotation", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_rotation(std::tuple<double, double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Rotation", _args, ::krpc::Connection::Returns::value);
}

inline int32_t Drawing::Text::size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Size", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_size(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Size", _args, ::krpc::Connection::Returns::value);
}

inline UI::FontStyle Drawing::Text::style() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Style", _args, ::krpc::Connection::Returns::value);
  UI::FontStyle _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_style(UI::FontStyle value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Style", _args, ::krpc::Connection::Returns::value);
}

inline bool Drawing::Text::visible() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Drawing", "Text_get_Visible", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Drawing::Text::set_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Drawing", "Text_set_Visible", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<std::string> Drawing::Text::available_fonts(::krpc::Connection& _connection) {
  auto _data = _connection.invoke("Drawing", "Text_static_AvailableFonts", {}, ::krpc::Connection::Returns::value);
    std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &_connection);
  return _result;
}

inline ::krpc::Stream<void> Drawing::Text::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Drawing", "Text_Remove", _args));
}

inline ::krpc::Stream<UI::TextAlignment> Drawing::Text::alignment_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::TextAlignment>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Alignment", _args));
}

inline ::krpc::Stream<UI::TextAnchor> Drawing::Text::anchor_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::TextAnchor>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Anchor", _args));
}

inline ::krpc::Stream<float> Drawing::Text::character_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Text_get_CharacterSize", _args));
}

inline ::krpc::Stream<StdLib::ColorRGB> Drawing::Text::color_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<StdLib::ColorRGB>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Color", _args));
}

inline ::krpc::Stream<std::string> Drawing::Text::content_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Content", _args));
}

inline ::krpc::Stream<bool> Drawing::Text::face_camera_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Text_get_FaceCamera", _args));
}

inline ::krpc::Stream<std::string> Drawing::Text::font_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Font", _args));
}

inline ::krpc::Stream<float> Drawing::Text::line_spacing_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Drawing", "Text_get_LineSpacing", _args));
}

inline ::krpc::Stream<std::string> Drawing::Text::material_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Material", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> Drawing::Text::position_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Position", _args));
}

inline ::krpc::Stream<SpaceCenter::ReferenceFrame> Drawing::Text::reference_frame_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::ReferenceFrame>(this->_connection, this->_connection.build_call("Drawing", "Text_get_ReferenceFrame", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> Drawing::Text::rotation_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Rotation", _args));
}

inline ::krpc::Stream<int32_t> Drawing::Text::size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Size", _args));
}

inline ::krpc::Stream<UI::FontStyle> Drawing::Text::style_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<UI::FontStyle>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Style", _args));
}

inline ::krpc::Stream<bool> Drawing::Text::visible_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Drawing", "Text_get_Visible", _args));
}

inline ::krpc::Stream<std::vector<std::string>> Drawing::Text::available_fonts_stream(::krpc::Connection& _connection) {
  return ::krpc::Stream<std::vector<std::string>>(_connection, _connection.build_call("Drawing", "Text_static_AvailableFonts"));
}

inline ::krpc::schema::ProcedureCall Drawing::Text::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_Remove", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::alignment_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Alignment", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_alignment_call(UI::TextAlignment value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Alignment", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::anchor_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Anchor", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_anchor_call(UI::TextAnchor value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Anchor", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::character_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_CharacterSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_character_size_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_CharacterSize", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::color_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_color_call(StdLib::ColorRGB value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Color", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::content_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Content", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_content_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Content", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::face_camera_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_FaceCamera", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_face_camera_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_FaceCamera", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::font_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Font", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_font_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Font", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::line_spacing_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_LineSpacing", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_line_spacing_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_LineSpacing", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::material_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_material_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Material", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::position_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Position", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_position_call(std::tuple<double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Position", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::reference_frame_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_reference_frame_call(SpaceCenter::ReferenceFrame value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_ReferenceFrame", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::rotation_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Rotation", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_rotation_call(std::tuple<double, double, double, double> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Rotation", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Size", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_size_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Size", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::style_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Style", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_style_call(UI::FontStyle value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Style", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::visible_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Drawing", "Text_get_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Drawing", "Text_set_Visible", _args);
}

inline ::krpc::schema::ProcedureCall Drawing::Text::available_fonts_call(::krpc::Connection& _connection) {
  return _connection.build_call("Drawing", "Text_static_AvailableFonts");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::remove_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_Remove");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::available_fonts_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_static_AvailableFonts");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::alignment_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Alignment");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_alignment_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Alignment");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::anchor_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Anchor");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_anchor_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Anchor");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::character_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_CharacterSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_character_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_CharacterSize");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_color_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Color");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::content_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Content");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_content_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Content");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::face_camera_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_FaceCamera");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_face_camera_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_FaceCamera");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::font_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Font");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_font_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Font");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::line_spacing_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_LineSpacing");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_line_spacing_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_LineSpacing");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_material_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Material");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::position_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Position");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_position_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Position");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_reference_frame_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_ReferenceFrame");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::rotation_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Rotation");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_rotation_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Rotation");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Size");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_size_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Size");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::style_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Style");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_style_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Style");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_get_Visible");
}

inline ::krpc::schema::ProcedureCall Drawing::Text::set_visible_call_template() {
  return ::krpc::Connection::build_call("Drawing", "Text_set_Visible");
}

inline Drawing::Text::Bound::Bound(const ::krpc::Connection& connection):
  _connection(connection) {}

inline std::vector<std::string> Drawing::Text::Bound::available_fonts() const {
  return Drawing::Text::available_fonts(_connection);
}

inline Drawing::Text::Bound Drawing::Text::bind(const ::krpc::Connection& connection) {
  return Bound(connection);
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
