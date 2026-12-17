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

class StdLib : public ::krpc::RemoteService {
 public:
  explicit StdLib(const ::krpc::Connection& connection);

  // Structure forward declarations
  struct AxisAngle;
  struct ColorRGB;
  struct ColorRGBA;

  /**
   * The file format of an image.
   */
  enum struct ImageFormat {
    /**
     * PNG, which is lossless.
     */
    png = 0,
    /**
     * JPEG, which is lossy, and smaller and faster to encode than PNG.
     */
    jpeg = 1
  };

  /**
   * The absolute value of a number.
   * @param x The number.
   */
  double abs(double x);

  /**
   * The angle, in radians, whose cosine is the given number.
   * @param x The number.
   */
  double acos(double x);

  /**
   * The angle, in radians, whose sine is the given number.
   * @param x The number.
   */
  double asin(double x);

  /**
   * The angle, in radians, whose tangent is the given number.
   * @param x The number.
   */
  double atan(double x);

  /**
   * The angle, in radians, between the positive x axis and the point `(x, y)`.
   * @param y The y coordinate.
   * @param x The x coordinate.
   */
  double atan2(double y, double x);

  /**
   * The smallest whole number greater than or equal to the given number.
   * @param x The number.
   */
  double ceiling(double x);

  /**
   * The given number limited to the given range.
   *
   * Throws an exception if the minimum is greater than the maximum.
   * @param x The number.
   * @param min The minimum of the range.
   * @param max The maximum of the range.
   */
  double clamp(double x, double min, double max);

  /**
   * The magnitude of the first number with the sign of the second.
   * @param x The number giving the magnitude.
   * @param y The number giving the sign.
   */
  double copy_sign(double x, double y);

  /**
   * The cosine of an angle, in radians.
   * @param x The angle.
   */
  double cos(double x);

  /**
   * The angle in radians of an angle in degrees.
   * @param x The angle in degrees.
   */
  double degrees_to_radians(double x);

  /**
   * The number e raised to the given power.
   * @param x The power.
   */
  double exp(double x);

  /**
   * The largest whole number less than or equal to the given number.
   * @param x The number.
   */
  double floor(double x);

  /**
   * The length of the hypotenuse of a right triangle with the given sides.
   * @param x The first side.
   * @param y The second side.
   */
  double hypot(double x, double y);

  /**
   * The interpolation parameter of a number between two others,
   * limited to the range 0 to 1.
   *
   * Returns 0 if the two numbers are equal.
   * @param a The number at 0.
   * @param b The number at 1.
   * @param x The number.
   */
  double inverse_lerp(double a, double b, double x);

  /**
   * Whether a number is neither infinite nor not a number.
   * @param x The number.
   */
  bool is_finite(double x);

  /**
   * Whether a number is not a number.
   * @param x The number.
   */
  bool is_nan(double x);

  /**
   * Linear interpolation between two numbers.
   *
   * The parameter is not limited to the range 0 to 1, and a value outside it
   * extrapolates.
   * @param a The number when t is 0.
   * @param b The number when t is 1.
   * @param t The interpolation parameter.
   */
  double lerp(double a, double b, double t);

  /**
   * The logarithm of a number, natural unless another base is given.
   * @param x The number.
   * @param new_base The base of the logarithm.
   */
  double log(double x, double new_base);

  /**
   * The base 10 logarithm of a number.
   * @param x The number.
   */
  double log10(double x);

  /**
   * The larger of two numbers.
   * @param x The first number.
   * @param y The second number.
   */
  double max(double x, double y);

  /**
   * The smaller of two numbers.
   * @param x The first number.
   * @param y The second number.
   */
  double min(double x, double y);

  /**
   * Writes a message to the game's log, for debugging.
   *
   * A function evaluated by a stream or an event prints on every update. The message is
   * written at the Info level, so a server log level of Warning or Error hides it.
   * @param message The message.
   */
  void print(std::string message);

  /**
   * The angle of the rotation that takes one rotation to another,
   * in radians, between 0 and π.
   *
   * Throws an exception if either quaternion is zero.
   * @param q The first rotation.
   * @param r The second rotation.
   */
  double quaternion_angle(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r);

  /**
   * The rotation about an axis by an angle.
   *
   * Throws an exception if the axis is zero.
   * @param axis The axis of rotation.
   * @param angle The angle of rotation, in radians.
   */
  std::tuple<double, double, double, double> quaternion_from_axis_angle(std::tuple<double, double, double> axis, double angle);

  /**
   * The shortest rotation that takes one direction onto another.
   *
   * Opposite directions give a half turn about an arbitrary perpendicular axis.
   * Throws an exception if either vector is zero.
   * @param u The direction to rotate from.
   * @param v The direction to rotate to.
   */
  std::tuple<double, double, double, double> quaternion_from_to_rotation(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  /**
   * The inverse of a rotation.
   *
   * Throws an exception if the quaternion is zero.
   * @param q The rotation.
   */
  std::tuple<double, double, double, double> quaternion_inverse(std::tuple<double, double, double, double> q);

  /**
   * The rotation that takes the z axis onto a forward direction, and the y axis
   * toward an up direction.
   *
   * The up direction need not be perpendicular to the forward direction. Throws an
   * exception if either vector is zero, or if they are parallel.
   * @param forward The direction of the z axis.
   * @param up The direction the y axis points toward.
   */
  std::tuple<double, double, double, double> quaternion_look_rotation(std::tuple<double, double, double> forward, std::tuple<double, double, double> up);

  /**
   * The composition of two rotations: the rotation r followed by the
   * rotation q.
   *
   * Throws an exception if either quaternion is zero.
   * @param q The second rotation.
   * @param r The first rotation.
   */
  std::tuple<double, double, double, double> quaternion_multiply(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r);

  /**
   * A vector rotated by a rotation.
   *
   * Throws an exception if the quaternion is zero.
   * @param q The rotation.
   * @param v The vector.
   */
  std::tuple<double, double, double> quaternion_rotate_vector(std::tuple<double, double, double, double> q, std::tuple<double, double, double> v);

  /**
   * Spherical linear interpolation between two rotations.
   *
   * The parameter is not limited to the range 0 to 1, and a value outside it
   * extrapolates. Throws an exception if either quaternion is zero.
   * @param q The rotation when t is 0.
   * @param r The rotation when t is 1.
   * @param t The interpolation parameter.
   */
  std::tuple<double, double, double, double> quaternion_slerp(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r, double t);

  /**
   * The axis and angle of a rotation.
   *
   * Throws an exception if the quaternion is zero.
   * @param q The rotation.
   */
  StdLib::AxisAngle quaternion_to_axis_angle(std::tuple<double, double, double, double> q);

  /**
   * The angle in degrees of an angle in radians.
   * @param x The angle in radians.
   */
  double radians_to_degrees(double x);

  /**
   * The given number rounded to the given number of decimal places,
   * with a halfway value rounded to the nearer even number.
   *
   * Throws an exception if the rounded value is too large for a double.
   * @param x The number.
   * @param digits The number of decimal places to round to.
   * Negative to round to tens, hundreds and beyond.
   */
  double round(double x, int32_t digits);

  /**
   * The given number rounded to the given number of decimal places,
   * with a halfway value rounded away from zero.
   *
   * Throws an exception if the rounded value is too large for a double.
   * @param x The number.
   * @param digits The number of decimal places to round to.
   * Negative to round to tens, hundreds and beyond.
   */
  double round_half_away_from_zero(double x, int32_t digits);

  /**
   * The given number rounded to the given number of decimal places,
   * with a halfway value rounded toward positive infinity.
   *
   * Throws an exception if the rounded value is too large for a double.
   * @param x The number.
   * @param digits The number of decimal places to round to.
   * Negative to round to tens, hundreds and beyond.
   */
  double round_half_up(double x, int32_t digits);

  /**
   * The sign of a number: -1 if it is negative, 1 if it is positive,
   * and 0 if it is zero or not a number.
   * @param x The number.
   */
  int32_t sign(double x);

  /**
   * The sine of an angle, in radians.
   * @param x The angle.
   */
  double sin(double x);

  /**
   * The square root of a number.
   * @param x The number.
   */
  double sqrt(double x);

  /**
   * The tangent of an angle, in radians.
   * @param x The angle.
   */
  double tan(double x);

  /**
   * The sum of two vectors.
   * @param u The first vector.
   * @param v The second vector.
   */
  std::tuple<double, double, double> vector_add(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  /**
   * The angle between two vectors, in radians, between 0 and π.
   *
   * Throws an exception if either vector is zero.
   * @param u The first vector.
   * @param v The second vector.
   */
  double vector_angle(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  /**
   * The cross product of two vectors.
   * @param u The first vector.
   * @param v The second vector.
   */
  std::tuple<double, double, double> vector_cross(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  /**
   * The distance between two positions.
   * @param u The first position.
   * @param v The second position.
   */
  double vector_distance(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  /**
   * The dot product of two vectors.
   * @param u The first vector.
   * @param v The second vector.
   */
  double vector_dot(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  /**
   * Linear interpolation between two vectors.
   *
   * The parameter is not limited to the range 0 to 1, and a value outside it
   * extrapolates.
   * @param u The vector when t is 0.
   * @param v The vector when t is 1.
   * @param t The interpolation parameter.
   */
  std::tuple<double, double, double> vector_lerp(std::tuple<double, double, double> u, std::tuple<double, double, double> v, double t);

  /**
   * The magnitude (length) of a vector.
   * @param v The vector.
   */
  double vector_magnitude(std::tuple<double, double, double> v);

  /**
   * A vector scaled to a magnitude of 1.
   *
   * Throws an exception if the vector is zero.
   * @param v The vector.
   */
  std::tuple<double, double, double> vector_normalize(std::tuple<double, double, double> v);

  /**
   * A vector scaled by a number.
   * @param v The vector.
   * @param scale The scaling factor.
   */
  std::tuple<double, double, double> vector_scale(std::tuple<double, double, double> v, double scale);

  /**
   * The difference of two vectors.
   * @param u The first vector.
   * @param v The second vector.
   */
  std::tuple<double, double, double> vector_subtract(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  /**
   * The constant e, the base of the natural logarithm.
   */
  double e();

  /**
   * The constant pi.
   */
  double pi();

  ::krpc::Stream<double> abs_stream(double x);

  ::krpc::Stream<double> acos_stream(double x);

  ::krpc::Stream<double> asin_stream(double x);

  ::krpc::Stream<double> atan_stream(double x);

  ::krpc::Stream<double> atan2_stream(double y, double x);

  ::krpc::Stream<double> ceiling_stream(double x);

  ::krpc::Stream<double> clamp_stream(double x, double min, double max);

  ::krpc::Stream<double> copy_sign_stream(double x, double y);

  ::krpc::Stream<double> cos_stream(double x);

  ::krpc::Stream<double> degrees_to_radians_stream(double x);

  ::krpc::Stream<double> exp_stream(double x);

  ::krpc::Stream<double> floor_stream(double x);

  ::krpc::Stream<double> hypot_stream(double x, double y);

  ::krpc::Stream<double> inverse_lerp_stream(double a, double b, double x);

  ::krpc::Stream<bool> is_finite_stream(double x);

  ::krpc::Stream<bool> is_nan_stream(double x);

  ::krpc::Stream<double> lerp_stream(double a, double b, double t);

  ::krpc::Stream<double> log_stream(double x, double new_base);

  ::krpc::Stream<double> log10_stream(double x);

  ::krpc::Stream<double> max_stream(double x, double y);

  ::krpc::Stream<double> min_stream(double x, double y);

  ::krpc::Stream<void> print_stream(std::string message);

  ::krpc::Stream<double> quaternion_angle_stream(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r);

  ::krpc::Stream<std::tuple<double, double, double, double>> quaternion_from_axis_angle_stream(std::tuple<double, double, double> axis, double angle);

  ::krpc::Stream<std::tuple<double, double, double, double>> quaternion_from_to_rotation_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::Stream<std::tuple<double, double, double, double>> quaternion_inverse_stream(std::tuple<double, double, double, double> q);

  ::krpc::Stream<std::tuple<double, double, double, double>> quaternion_look_rotation_stream(std::tuple<double, double, double> forward, std::tuple<double, double, double> up);

  ::krpc::Stream<std::tuple<double, double, double, double>> quaternion_multiply_stream(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r);

  ::krpc::Stream<std::tuple<double, double, double>> quaternion_rotate_vector_stream(std::tuple<double, double, double, double> q, std::tuple<double, double, double> v);

  ::krpc::Stream<std::tuple<double, double, double, double>> quaternion_slerp_stream(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r, double t);

  ::krpc::Stream<StdLib::AxisAngle> quaternion_to_axis_angle_stream(std::tuple<double, double, double, double> q);

  ::krpc::Stream<double> radians_to_degrees_stream(double x);

  ::krpc::Stream<double> round_stream(double x, int32_t digits);

  ::krpc::Stream<double> round_half_away_from_zero_stream(double x, int32_t digits);

  ::krpc::Stream<double> round_half_up_stream(double x, int32_t digits);

  ::krpc::Stream<int32_t> sign_stream(double x);

  ::krpc::Stream<double> sin_stream(double x);

  ::krpc::Stream<double> sqrt_stream(double x);

  ::krpc::Stream<double> tan_stream(double x);

  ::krpc::Stream<std::tuple<double, double, double>> vector_add_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::Stream<double> vector_angle_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::Stream<std::tuple<double, double, double>> vector_cross_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::Stream<double> vector_distance_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::Stream<double> vector_dot_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::Stream<std::tuple<double, double, double>> vector_lerp_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v, double t);

  ::krpc::Stream<double> vector_magnitude_stream(std::tuple<double, double, double> v);

  ::krpc::Stream<std::tuple<double, double, double>> vector_normalize_stream(std::tuple<double, double, double> v);

  ::krpc::Stream<std::tuple<double, double, double>> vector_scale_stream(std::tuple<double, double, double> v, double scale);

  ::krpc::Stream<std::tuple<double, double, double>> vector_subtract_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::Stream<double> e_stream();

  ::krpc::Stream<double> pi_stream();

  ::krpc::schema::ProcedureCall abs_call(double x);

  ::krpc::schema::ProcedureCall acos_call(double x);

  ::krpc::schema::ProcedureCall asin_call(double x);

  ::krpc::schema::ProcedureCall atan_call(double x);

  ::krpc::schema::ProcedureCall atan2_call(double y, double x);

  ::krpc::schema::ProcedureCall ceiling_call(double x);

  ::krpc::schema::ProcedureCall clamp_call(double x, double min, double max);

  ::krpc::schema::ProcedureCall copy_sign_call(double x, double y);

  ::krpc::schema::ProcedureCall cos_call(double x);

  ::krpc::schema::ProcedureCall degrees_to_radians_call(double x);

  ::krpc::schema::ProcedureCall exp_call(double x);

  ::krpc::schema::ProcedureCall floor_call(double x);

  ::krpc::schema::ProcedureCall hypot_call(double x, double y);

  ::krpc::schema::ProcedureCall inverse_lerp_call(double a, double b, double x);

  ::krpc::schema::ProcedureCall is_finite_call(double x);

  ::krpc::schema::ProcedureCall is_nan_call(double x);

  ::krpc::schema::ProcedureCall lerp_call(double a, double b, double t);

  ::krpc::schema::ProcedureCall log_call(double x, double new_base);

  ::krpc::schema::ProcedureCall log10_call(double x);

  ::krpc::schema::ProcedureCall max_call(double x, double y);

  ::krpc::schema::ProcedureCall min_call(double x, double y);

  ::krpc::schema::ProcedureCall print_call(std::string message);

  ::krpc::schema::ProcedureCall quaternion_angle_call(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r);

  ::krpc::schema::ProcedureCall quaternion_from_axis_angle_call(std::tuple<double, double, double> axis, double angle);

  ::krpc::schema::ProcedureCall quaternion_from_to_rotation_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall quaternion_inverse_call(std::tuple<double, double, double, double> q);

  ::krpc::schema::ProcedureCall quaternion_look_rotation_call(std::tuple<double, double, double> forward, std::tuple<double, double, double> up);

  ::krpc::schema::ProcedureCall quaternion_multiply_call(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r);

  ::krpc::schema::ProcedureCall quaternion_rotate_vector_call(std::tuple<double, double, double, double> q, std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall quaternion_slerp_call(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r, double t);

  ::krpc::schema::ProcedureCall quaternion_to_axis_angle_call(std::tuple<double, double, double, double> q);

  ::krpc::schema::ProcedureCall radians_to_degrees_call(double x);

  ::krpc::schema::ProcedureCall round_call(double x, int32_t digits);

  ::krpc::schema::ProcedureCall round_half_away_from_zero_call(double x, int32_t digits);

  ::krpc::schema::ProcedureCall round_half_up_call(double x, int32_t digits);

  ::krpc::schema::ProcedureCall sign_call(double x);

  ::krpc::schema::ProcedureCall sin_call(double x);

  ::krpc::schema::ProcedureCall sqrt_call(double x);

  ::krpc::schema::ProcedureCall tan_call(double x);

  ::krpc::schema::ProcedureCall vector_add_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall vector_angle_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall vector_cross_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall vector_distance_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall vector_dot_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall vector_lerp_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v, double t);

  ::krpc::schema::ProcedureCall vector_magnitude_call(std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall vector_normalize_call(std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall vector_scale_call(std::tuple<double, double, double> v, double scale);

  ::krpc::schema::ProcedureCall vector_subtract_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v);

  ::krpc::schema::ProcedureCall e_call();

  ::krpc::schema::ProcedureCall pi_call();

  static ::krpc::schema::ProcedureCall abs_call_template();

  static ::krpc::schema::ProcedureCall acos_call_template();

  static ::krpc::schema::ProcedureCall asin_call_template();

  static ::krpc::schema::ProcedureCall atan_call_template();

  static ::krpc::schema::ProcedureCall atan2_call_template();

  static ::krpc::schema::ProcedureCall ceiling_call_template();

  static ::krpc::schema::ProcedureCall clamp_call_template();

  static ::krpc::schema::ProcedureCall copy_sign_call_template();

  static ::krpc::schema::ProcedureCall cos_call_template();

  static ::krpc::schema::ProcedureCall degrees_to_radians_call_template();

  static ::krpc::schema::ProcedureCall exp_call_template();

  static ::krpc::schema::ProcedureCall floor_call_template();

  static ::krpc::schema::ProcedureCall hypot_call_template();

  static ::krpc::schema::ProcedureCall inverse_lerp_call_template();

  static ::krpc::schema::ProcedureCall is_finite_call_template();

  static ::krpc::schema::ProcedureCall is_nan_call_template();

  static ::krpc::schema::ProcedureCall lerp_call_template();

  static ::krpc::schema::ProcedureCall log_call_template();

  static ::krpc::schema::ProcedureCall log10_call_template();

  static ::krpc::schema::ProcedureCall max_call_template();

  static ::krpc::schema::ProcedureCall min_call_template();

  static ::krpc::schema::ProcedureCall print_call_template();

  static ::krpc::schema::ProcedureCall quaternion_angle_call_template();

  static ::krpc::schema::ProcedureCall quaternion_from_axis_angle_call_template();

  static ::krpc::schema::ProcedureCall quaternion_from_to_rotation_call_template();

  static ::krpc::schema::ProcedureCall quaternion_inverse_call_template();

  static ::krpc::schema::ProcedureCall quaternion_look_rotation_call_template();

  static ::krpc::schema::ProcedureCall quaternion_multiply_call_template();

  static ::krpc::schema::ProcedureCall quaternion_rotate_vector_call_template();

  static ::krpc::schema::ProcedureCall quaternion_slerp_call_template();

  static ::krpc::schema::ProcedureCall quaternion_to_axis_angle_call_template();

  static ::krpc::schema::ProcedureCall radians_to_degrees_call_template();

  static ::krpc::schema::ProcedureCall round_call_template();

  static ::krpc::schema::ProcedureCall round_half_away_from_zero_call_template();

  static ::krpc::schema::ProcedureCall round_half_up_call_template();

  static ::krpc::schema::ProcedureCall sign_call_template();

  static ::krpc::schema::ProcedureCall sin_call_template();

  static ::krpc::schema::ProcedureCall sqrt_call_template();

  static ::krpc::schema::ProcedureCall tan_call_template();

  static ::krpc::schema::ProcedureCall vector_add_call_template();

  static ::krpc::schema::ProcedureCall vector_angle_call_template();

  static ::krpc::schema::ProcedureCall vector_cross_call_template();

  static ::krpc::schema::ProcedureCall vector_distance_call_template();

  static ::krpc::schema::ProcedureCall vector_dot_call_template();

  static ::krpc::schema::ProcedureCall vector_lerp_call_template();

  static ::krpc::schema::ProcedureCall vector_magnitude_call_template();

  static ::krpc::schema::ProcedureCall vector_normalize_call_template();

  static ::krpc::schema::ProcedureCall vector_scale_call_template();

  static ::krpc::schema::ProcedureCall vector_subtract_call_template();

  static ::krpc::schema::ProcedureCall e_call_template();

  static ::krpc::schema::ProcedureCall pi_call_template();

  /**
   * A rotation as an axis and an angle.
   *
   * See krpc::services::StdLib::quaternion_to_axis_angle().
   */
  struct AxisAngle {
    /**
     * The axis of the rotation, as a unit vector, or zero for no rotation.
     */
    std::tuple<double, double, double> axis;
    /**
     * The angle of the rotation, in radians between 0 and π.
     */
    double angle;

    AxisAngle() : axis(), angle() {}

    AxisAngle(std::tuple<double, double, double> axis, double angle) :
axis(axis), angle(angle) {}

    bool operator==(const AxisAngle& other) const {
      return this->axis == other.axis && this->angle == other.angle;
    }

    bool operator!=(const AxisAngle& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const AxisAngle& other) const {
      if (axis < other.axis)
        return true;
      if (other.axis < axis)
        return false;
      if (angle < other.angle)
        return true;
      return false;
    }

    bool operator>(const AxisAngle& other) const {
      return other < *this;
    }

    bool operator<=(const AxisAngle& other) const {
      return !(other < *this);
    }

    bool operator>=(const AxisAngle& other) const {
      return !(*this < other);
    }
  };

  /**
   * A color, as red, green and blue components between 0 and 1.
   */
  struct ColorRGB {
    /**
     * The red component.
     */
    float r;
    /**
     * The green component.
     */
    float g;
    /**
     * The blue component.
     */
    float b;

    ColorRGB() : r(), g(), b() {}

    ColorRGB(float r, float g, float b) :
r(r), g(g), b(b) {}

    bool operator==(const ColorRGB& other) const {
      return this->r == other.r && this->g == other.g && this->b == other.b;
    }

    bool operator!=(const ColorRGB& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const ColorRGB& other) const {
      if (r < other.r)
        return true;
      if (other.r < r)
        return false;
      if (g < other.g)
        return true;
      if (other.g < g)
        return false;
      if (b < other.b)
        return true;
      return false;
    }

    bool operator>(const ColorRGB& other) const {
      return other < *this;
    }

    bool operator<=(const ColorRGB& other) const {
      return !(other < *this);
    }

    bool operator>=(const ColorRGB& other) const {
      return !(*this < other);
    }
  };

  /**
   * A color, as red, green, blue and alpha components between 0 and 1.
   *
   * An alpha of 0 is fully transparent and 1 is fully opaque.
   */
  struct ColorRGBA {
    /**
     * The red component.
     */
    float r;
    /**
     * The green component.
     */
    float g;
    /**
     * The blue component.
     */
    float b;
    /**
     * The alpha component.
     */
    float a;

    ColorRGBA() : r(), g(), b(), a() {}

    ColorRGBA(float r, float g, float b, float a) :
r(r), g(g), b(b), a(a) {}

    bool operator==(const ColorRGBA& other) const {
      return this->r == other.r && this->g == other.g && this->b == other.b && this->a == other.a;
    }

    bool operator!=(const ColorRGBA& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const ColorRGBA& other) const {
      if (r < other.r)
        return true;
      if (other.r < r)
        return false;
      if (g < other.g)
        return true;
      if (other.g < g)
        return false;
      if (b < other.b)
        return true;
      if (other.b < b)
        return false;
      if (a < other.a)
        return true;
      return false;
    }

    bool operator>(const ColorRGBA& other) const {
      return other < *this;
    }

    bool operator<=(const ColorRGBA& other) const {
      return !(other < *this);
    }

    bool operator>=(const ColorRGBA& other) const {
      return !(*this < other);
    }
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::StdLib::ImageFormat& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::StdLib::AxisAngle& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.axis));
    structMessage.add_items(encode_item(value.angle));
    return krpc::encoder::encode(structMessage);
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::StdLib::ColorRGB& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.r));
    structMessage.add_items(encode_item(value.g));
    structMessage.add_items(encode_item(value.b));
    return krpc::encoder::encode(structMessage);
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::StdLib::ColorRGBA& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.r));
    structMessage.add_items(encode_item(value.g));
    structMessage.add_items(encode_item(value.b));
    structMessage.add_items(encode_item(value.a));
    return krpc::encoder::encode(structMessage);
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::StdLib::ImageFormat& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::StdLib::ImageFormat>(x);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::StdLib::AxisAngle& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 2)
      throw EncodingError("Value for AxisAngle does not have all of its fields");
    decode_item(value.axis, structMessage.items(0), connection);
    decode_item(value.angle, structMessage.items(1), connection);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::StdLib::ColorRGB& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 3)
      throw EncodingError("Value for ColorRGB does not have all of its fields");
    decode_item(value.r, structMessage.items(0), connection);
    decode_item(value.g, structMessage.items(1), connection);
    decode_item(value.b, structMessage.items(2), connection);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::StdLib::ColorRGBA& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 4)
      throw EncodingError("Value for ColorRGBA does not have all of its fields");
    decode_item(value.r, structMessage.items(0), connection);
    decode_item(value.g, structMessage.items(1), connection);
    decode_item(value.b, structMessage.items(2), connection);
    decode_item(value.a, structMessage.items(3), connection);
  }

}  // namespace decoder

inline std::size_t hash_value(const services::StdLib::AxisAngle& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.axis));
  hash_combine(&seed, hash_value(value.angle));
  return seed;
}

inline std::size_t hash_value(const services::StdLib::ColorRGB& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.r));
  hash_combine(&seed, hash_value(value.g));
  hash_combine(&seed, hash_value(value.b));
  return seed;
}

inline std::size_t hash_value(const services::StdLib::ColorRGBA& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.r));
  hash_combine(&seed, hash_value(value.g));
  hash_combine(&seed, hash_value(value.b));
  hash_combine(&seed, hash_value(value.a));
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

inline StdLib::StdLib(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline double StdLib::abs(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Abs", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::acos(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Acos", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::asin(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Asin", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::atan(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Atan", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::atan2(double y, double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(y));
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Atan2", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::ceiling(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Ceiling", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::clamp(double x, double min, double max) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(min));
  _args.push_back(encoder::encode_arg(max));
  auto _data = this->_connection.invoke("StdLib", "Clamp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::copy_sign(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  auto _data = this->_connection.invoke("StdLib", "CopySign", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::cos(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Cos", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::degrees_to_radians(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "DegreesToRadians", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::exp(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Exp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::floor(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Floor", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::hypot(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  auto _data = this->_connection.invoke("StdLib", "Hypot", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::inverse_lerp(double a, double b, double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(a));
  _args.push_back(encoder::encode_arg(b));
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "InverseLerp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool StdLib::is_finite(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "IsFinite", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool StdLib::is_nan(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "IsNan", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::lerp(double a, double b, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(a));
  _args.push_back(encoder::encode_arg(b));
  _args.push_back(encoder::encode_arg(t));
  auto _data = this->_connection.invoke("StdLib", "Lerp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::log(double x, double new_base = 2.718281828459045) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(new_base));
  auto _data = this->_connection.invoke("StdLib", "Log", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::log10(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Log10", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::max(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  auto _data = this->_connection.invoke("StdLib", "Max", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::min(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  auto _data = this->_connection.invoke("StdLib", "Min", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void StdLib::print(std::string message) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(message));
  this->_connection.invoke("StdLib", "Print", _args, ::krpc::Connection::Returns::value);
}

inline double StdLib::quaternion_angle(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  auto _data = this->_connection.invoke("StdLib", "QuaternionAngle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double, double> StdLib::quaternion_from_axis_angle(std::tuple<double, double, double> axis, double angle) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(axis));
  _args.push_back(encoder::encode_arg(angle));
  auto _data = this->_connection.invoke("StdLib", "QuaternionFromAxisAngle", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double, double> StdLib::quaternion_from_to_rotation(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "QuaternionFromToRotation", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double, double> StdLib::quaternion_inverse(std::tuple<double, double, double, double> q) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(q));
  auto _data = this->_connection.invoke("StdLib", "QuaternionInverse", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double, double> StdLib::quaternion_look_rotation(std::tuple<double, double, double> forward, std::tuple<double, double, double> up) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(forward));
  _args.push_back(encoder::encode_arg(up));
  auto _data = this->_connection.invoke("StdLib", "QuaternionLookRotation", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double, double> StdLib::quaternion_multiply(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  auto _data = this->_connection.invoke("StdLib", "QuaternionMultiply", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> StdLib::quaternion_rotate_vector(std::tuple<double, double, double, double> q, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "QuaternionRotateVector", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double, double> StdLib::quaternion_slerp(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  _args.push_back(encoder::encode_arg(t));
  auto _data = this->_connection.invoke("StdLib", "QuaternionSlerp", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline StdLib::AxisAngle StdLib::quaternion_to_axis_angle(std::tuple<double, double, double, double> q) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(q));
  auto _data = this->_connection.invoke("StdLib", "QuaternionToAxisAngle", _args, ::krpc::Connection::Returns::value);
  StdLib::AxisAngle _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::radians_to_degrees(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "RadiansToDegrees", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::round(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  auto _data = this->_connection.invoke("StdLib", "Round", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::round_half_away_from_zero(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  auto _data = this->_connection.invoke("StdLib", "RoundHalfAwayFromZero", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::round_half_up(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  auto _data = this->_connection.invoke("StdLib", "RoundHalfUp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t StdLib::sign(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Sign", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::sin(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Sin", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::sqrt(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Sqrt", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::tan(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  auto _data = this->_connection.invoke("StdLib", "Tan", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> StdLib::vector_add(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "VectorAdd", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::vector_angle(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "VectorAngle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> StdLib::vector_cross(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "VectorCross", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::vector_distance(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "VectorDistance", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::vector_dot(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "VectorDot", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> StdLib::vector_lerp(std::tuple<double, double, double> u, std::tuple<double, double, double> v, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  _args.push_back(encoder::encode_arg(t));
  auto _data = this->_connection.invoke("StdLib", "VectorLerp", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::vector_magnitude(std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "VectorMagnitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> StdLib::vector_normalize(std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "VectorNormalize", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> StdLib::vector_scale(std::tuple<double, double, double> v, double scale) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(v));
  _args.push_back(encoder::encode_arg(scale));
  auto _data = this->_connection.invoke("StdLib", "VectorScale", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> StdLib::vector_subtract(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  auto _data = this->_connection.invoke("StdLib", "VectorSubtract", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::e() {
  auto _data = this->_connection.invoke("StdLib", "get_E", {}, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double StdLib::pi() {
  auto _data = this->_connection.invoke("StdLib", "get_Pi", {}, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<double> StdLib::abs_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Abs", _args));
}

inline ::krpc::Stream<double> StdLib::acos_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Acos", _args));
}

inline ::krpc::Stream<double> StdLib::asin_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Asin", _args));
}

inline ::krpc::Stream<double> StdLib::atan_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Atan", _args));
}

inline ::krpc::Stream<double> StdLib::atan2_stream(double y, double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(y));
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Atan2", _args));
}

inline ::krpc::Stream<double> StdLib::ceiling_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Ceiling", _args));
}

inline ::krpc::Stream<double> StdLib::clamp_stream(double x, double min, double max) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(min));
  _args.push_back(encoder::encode_arg(max));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Clamp", _args));
}

inline ::krpc::Stream<double> StdLib::copy_sign_stream(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "CopySign", _args));
}

inline ::krpc::Stream<double> StdLib::cos_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Cos", _args));
}

inline ::krpc::Stream<double> StdLib::degrees_to_radians_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "DegreesToRadians", _args));
}

inline ::krpc::Stream<double> StdLib::exp_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Exp", _args));
}

inline ::krpc::Stream<double> StdLib::floor_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Floor", _args));
}

inline ::krpc::Stream<double> StdLib::hypot_stream(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Hypot", _args));
}

inline ::krpc::Stream<double> StdLib::inverse_lerp_stream(double a, double b, double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(a));
  _args.push_back(encoder::encode_arg(b));
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "InverseLerp", _args));
}

inline ::krpc::Stream<bool> StdLib::is_finite_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("StdLib", "IsFinite", _args));
}

inline ::krpc::Stream<bool> StdLib::is_nan_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("StdLib", "IsNan", _args));
}

inline ::krpc::Stream<double> StdLib::lerp_stream(double a, double b, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(a));
  _args.push_back(encoder::encode_arg(b));
  _args.push_back(encoder::encode_arg(t));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Lerp", _args));
}

inline ::krpc::Stream<double> StdLib::log_stream(double x, double new_base = 2.718281828459045) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(new_base));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Log", _args));
}

inline ::krpc::Stream<double> StdLib::log10_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Log10", _args));
}

inline ::krpc::Stream<double> StdLib::max_stream(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Max", _args));
}

inline ::krpc::Stream<double> StdLib::min_stream(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Min", _args));
}

inline ::krpc::Stream<void> StdLib::print_stream(std::string message) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(message));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("StdLib", "Print", _args));
}

inline ::krpc::Stream<double> StdLib::quaternion_angle_stream(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "QuaternionAngle", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> StdLib::quaternion_from_axis_angle_stream(std::tuple<double, double, double> axis, double angle) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(axis));
  _args.push_back(encoder::encode_arg(angle));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "QuaternionFromAxisAngle", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> StdLib::quaternion_from_to_rotation_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "QuaternionFromToRotation", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> StdLib::quaternion_inverse_stream(std::tuple<double, double, double, double> q) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(q));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "QuaternionInverse", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> StdLib::quaternion_look_rotation_stream(std::tuple<double, double, double> forward, std::tuple<double, double, double> up) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(forward));
  _args.push_back(encoder::encode_arg(up));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "QuaternionLookRotation", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> StdLib::quaternion_multiply_stream(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "QuaternionMultiply", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> StdLib::quaternion_rotate_vector_stream(std::tuple<double, double, double, double> q, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "QuaternionRotateVector", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double, double>> StdLib::quaternion_slerp_stream(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  _args.push_back(encoder::encode_arg(t));
  return ::krpc::Stream<std::tuple<double, double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "QuaternionSlerp", _args));
}

inline ::krpc::Stream<StdLib::AxisAngle> StdLib::quaternion_to_axis_angle_stream(std::tuple<double, double, double, double> q) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(q));
  return ::krpc::Stream<StdLib::AxisAngle>(this->_connection, this->_connection.build_call("StdLib", "QuaternionToAxisAngle", _args));
}

inline ::krpc::Stream<double> StdLib::radians_to_degrees_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "RadiansToDegrees", _args));
}

inline ::krpc::Stream<double> StdLib::round_stream(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Round", _args));
}

inline ::krpc::Stream<double> StdLib::round_half_away_from_zero_stream(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "RoundHalfAwayFromZero", _args));
}

inline ::krpc::Stream<double> StdLib::round_half_up_stream(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "RoundHalfUp", _args));
}

inline ::krpc::Stream<int32_t> StdLib::sign_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("StdLib", "Sign", _args));
}

inline ::krpc::Stream<double> StdLib::sin_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Sin", _args));
}

inline ::krpc::Stream<double> StdLib::sqrt_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Sqrt", _args));
}

inline ::krpc::Stream<double> StdLib::tan_stream(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "Tan", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> StdLib::vector_add_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "VectorAdd", _args));
}

inline ::krpc::Stream<double> StdLib::vector_angle_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "VectorAngle", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> StdLib::vector_cross_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "VectorCross", _args));
}

inline ::krpc::Stream<double> StdLib::vector_distance_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "VectorDistance", _args));
}

inline ::krpc::Stream<double> StdLib::vector_dot_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "VectorDot", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> StdLib::vector_lerp_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  _args.push_back(encoder::encode_arg(t));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "VectorLerp", _args));
}

inline ::krpc::Stream<double> StdLib::vector_magnitude_stream(std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "VectorMagnitude", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> StdLib::vector_normalize_stream(std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "VectorNormalize", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> StdLib::vector_scale_stream(std::tuple<double, double, double> v, double scale) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(v));
  _args.push_back(encoder::encode_arg(scale));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "VectorScale", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> StdLib::vector_subtract_stream(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("StdLib", "VectorSubtract", _args));
}

inline ::krpc::Stream<double> StdLib::e_stream() {
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "get_E"));
}

inline ::krpc::Stream<double> StdLib::pi_stream() {
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("StdLib", "get_Pi"));
}

inline ::krpc::schema::ProcedureCall StdLib::abs_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Abs", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::acos_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Acos", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::asin_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Asin", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::atan_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Atan", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::atan2_call(double y, double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(y));
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Atan2", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::ceiling_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Ceiling", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::clamp_call(double x, double min, double max) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(min));
  _args.push_back(encoder::encode_arg(max));
  return this->_connection.build_call("StdLib", "Clamp", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::copy_sign_call(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  return this->_connection.build_call("StdLib", "CopySign", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::cos_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Cos", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::degrees_to_radians_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "DegreesToRadians", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::exp_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Exp", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::floor_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Floor", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::hypot_call(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  return this->_connection.build_call("StdLib", "Hypot", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::inverse_lerp_call(double a, double b, double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(a));
  _args.push_back(encoder::encode_arg(b));
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "InverseLerp", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::is_finite_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "IsFinite", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::is_nan_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "IsNan", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::lerp_call(double a, double b, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(a));
  _args.push_back(encoder::encode_arg(b));
  _args.push_back(encoder::encode_arg(t));
  return this->_connection.build_call("StdLib", "Lerp", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::log_call(double x, double new_base = 2.718281828459045) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(new_base));
  return this->_connection.build_call("StdLib", "Log", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::log10_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Log10", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::max_call(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  return this->_connection.build_call("StdLib", "Max", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::min_call(double x, double y) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(y));
  return this->_connection.build_call("StdLib", "Min", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::print_call(std::string message) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(message));
  return this->_connection.build_call("StdLib", "Print", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_angle_call(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  return this->_connection.build_call("StdLib", "QuaternionAngle", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_from_axis_angle_call(std::tuple<double, double, double> axis, double angle) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(axis));
  _args.push_back(encoder::encode_arg(angle));
  return this->_connection.build_call("StdLib", "QuaternionFromAxisAngle", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_from_to_rotation_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "QuaternionFromToRotation", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_inverse_call(std::tuple<double, double, double, double> q) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(q));
  return this->_connection.build_call("StdLib", "QuaternionInverse", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_look_rotation_call(std::tuple<double, double, double> forward, std::tuple<double, double, double> up) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(forward));
  _args.push_back(encoder::encode_arg(up));
  return this->_connection.build_call("StdLib", "QuaternionLookRotation", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_multiply_call(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  return this->_connection.build_call("StdLib", "QuaternionMultiply", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_rotate_vector_call(std::tuple<double, double, double, double> q, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "QuaternionRotateVector", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_slerp_call(std::tuple<double, double, double, double> q, std::tuple<double, double, double, double> r, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(q));
  _args.push_back(encoder::encode_arg(r));
  _args.push_back(encoder::encode_arg(t));
  return this->_connection.build_call("StdLib", "QuaternionSlerp", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_to_axis_angle_call(std::tuple<double, double, double, double> q) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(q));
  return this->_connection.build_call("StdLib", "QuaternionToAxisAngle", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::radians_to_degrees_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "RadiansToDegrees", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::round_call(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  return this->_connection.build_call("StdLib", "Round", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::round_half_away_from_zero_call(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  return this->_connection.build_call("StdLib", "RoundHalfAwayFromZero", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::round_half_up_call(double x, int32_t digits = 0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(x));
  _args.push_back(encoder::encode_arg(digits));
  return this->_connection.build_call("StdLib", "RoundHalfUp", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::sign_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Sign", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::sin_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Sin", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::sqrt_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Sqrt", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::tan_call(double x) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(x));
  return this->_connection.build_call("StdLib", "Tan", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_add_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "VectorAdd", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_angle_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "VectorAngle", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_cross_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "VectorCross", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_distance_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "VectorDistance", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_dot_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "VectorDot", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_lerp_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v, double t) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  _args.push_back(encoder::encode_arg(t));
  return this->_connection.build_call("StdLib", "VectorLerp", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_magnitude_call(std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "VectorMagnitude", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_normalize_call(std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "VectorNormalize", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_scale_call(std::tuple<double, double, double> v, double scale) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(v));
  _args.push_back(encoder::encode_arg(scale));
  return this->_connection.build_call("StdLib", "VectorScale", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::vector_subtract_call(std::tuple<double, double, double> u, std::tuple<double, double, double> v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(u));
  _args.push_back(encoder::encode_arg(v));
  return this->_connection.build_call("StdLib", "VectorSubtract", _args);
}

inline ::krpc::schema::ProcedureCall StdLib::e_call() {
  return this->_connection.build_call("StdLib", "get_E");
}

inline ::krpc::schema::ProcedureCall StdLib::pi_call() {
  return this->_connection.build_call("StdLib", "get_Pi");
}

inline ::krpc::schema::ProcedureCall StdLib::abs_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Abs");
}

inline ::krpc::schema::ProcedureCall StdLib::acos_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Acos");
}

inline ::krpc::schema::ProcedureCall StdLib::asin_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Asin");
}

inline ::krpc::schema::ProcedureCall StdLib::atan_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Atan");
}

inline ::krpc::schema::ProcedureCall StdLib::atan2_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Atan2");
}

inline ::krpc::schema::ProcedureCall StdLib::ceiling_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Ceiling");
}

inline ::krpc::schema::ProcedureCall StdLib::clamp_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Clamp");
}

inline ::krpc::schema::ProcedureCall StdLib::copy_sign_call_template() {
  return ::krpc::Connection::build_call("StdLib", "CopySign");
}

inline ::krpc::schema::ProcedureCall StdLib::cos_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Cos");
}

inline ::krpc::schema::ProcedureCall StdLib::degrees_to_radians_call_template() {
  return ::krpc::Connection::build_call("StdLib", "DegreesToRadians");
}

inline ::krpc::schema::ProcedureCall StdLib::exp_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Exp");
}

inline ::krpc::schema::ProcedureCall StdLib::floor_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Floor");
}

inline ::krpc::schema::ProcedureCall StdLib::hypot_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Hypot");
}

inline ::krpc::schema::ProcedureCall StdLib::inverse_lerp_call_template() {
  return ::krpc::Connection::build_call("StdLib", "InverseLerp");
}

inline ::krpc::schema::ProcedureCall StdLib::is_finite_call_template() {
  return ::krpc::Connection::build_call("StdLib", "IsFinite");
}

inline ::krpc::schema::ProcedureCall StdLib::is_nan_call_template() {
  return ::krpc::Connection::build_call("StdLib", "IsNan");
}

inline ::krpc::schema::ProcedureCall StdLib::lerp_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Lerp");
}

inline ::krpc::schema::ProcedureCall StdLib::log_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Log");
}

inline ::krpc::schema::ProcedureCall StdLib::log10_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Log10");
}

inline ::krpc::schema::ProcedureCall StdLib::max_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Max");
}

inline ::krpc::schema::ProcedureCall StdLib::min_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Min");
}

inline ::krpc::schema::ProcedureCall StdLib::print_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Print");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_angle_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionAngle");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_from_axis_angle_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionFromAxisAngle");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_from_to_rotation_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionFromToRotation");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_inverse_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionInverse");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_look_rotation_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionLookRotation");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_multiply_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionMultiply");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_rotate_vector_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionRotateVector");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_slerp_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionSlerp");
}

inline ::krpc::schema::ProcedureCall StdLib::quaternion_to_axis_angle_call_template() {
  return ::krpc::Connection::build_call("StdLib", "QuaternionToAxisAngle");
}

inline ::krpc::schema::ProcedureCall StdLib::radians_to_degrees_call_template() {
  return ::krpc::Connection::build_call("StdLib", "RadiansToDegrees");
}

inline ::krpc::schema::ProcedureCall StdLib::round_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Round");
}

inline ::krpc::schema::ProcedureCall StdLib::round_half_away_from_zero_call_template() {
  return ::krpc::Connection::build_call("StdLib", "RoundHalfAwayFromZero");
}

inline ::krpc::schema::ProcedureCall StdLib::round_half_up_call_template() {
  return ::krpc::Connection::build_call("StdLib", "RoundHalfUp");
}

inline ::krpc::schema::ProcedureCall StdLib::sign_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Sign");
}

inline ::krpc::schema::ProcedureCall StdLib::sin_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Sin");
}

inline ::krpc::schema::ProcedureCall StdLib::sqrt_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Sqrt");
}

inline ::krpc::schema::ProcedureCall StdLib::tan_call_template() {
  return ::krpc::Connection::build_call("StdLib", "Tan");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_add_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorAdd");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_angle_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorAngle");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_cross_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorCross");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_distance_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorDistance");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_dot_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorDot");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_lerp_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorLerp");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_magnitude_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorMagnitude");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_normalize_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorNormalize");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_scale_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorScale");
}

inline ::krpc::schema::ProcedureCall StdLib::vector_subtract_call_template() {
  return ::krpc::Connection::build_call("StdLib", "VectorSubtract");
}

inline ::krpc::schema::ProcedureCall StdLib::e_call_template() {
  return ::krpc::Connection::build_call("StdLib", "get_E");
}

inline ::krpc::schema::ProcedureCall StdLib::pi_call_template() {
  return ::krpc::Connection::build_call("StdLib", "get_Pi");
}
}  // namespace services

}  // namespace krpc

// A structure is a type of this program's own, so unlike a tuple it can be given a std::hash,
// and an unordered container of one needs nothing further.
namespace std {

template <>
struct hash<krpc::services::StdLib::AxisAngle> {
  std::size_t operator()(const krpc::services::StdLib::AxisAngle& value) const {
    return krpc::hash_value(value);
  }
};

template <>
struct hash<krpc::services::StdLib::ColorRGB> {
  std::size_t operator()(const krpc::services::StdLib::ColorRGB& value) const {
    return krpc::hash_value(value);
  }
};

template <>
struct hash<krpc::services::StdLib::ColorRGBA> {
  std::size_t operator()(const krpc::services::StdLib::ColorRGBA& value) const {
    return krpc::hash_value(value);
  }
};

}  // namespace std

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
