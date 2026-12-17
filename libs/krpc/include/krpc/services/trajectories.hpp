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

class Trajectories : public ::krpc::RemoteService {
 public:
  explicit Trajectories(const ::krpc::Connection& connection);

  // Class forward declarations
  class DescentProfile;
  class DescentProfileNode;
  class Patch;

  /**
   * The reference for the angle of a descent profile node.
   */
  enum struct DescentProfileMode {
    /**
     * The angle of attack, from prograde.
     */
    angle_of_attack = 0,
    /**
     * The angle from the horizon.
     */
    horizon = 1
  };

  /**
   * Clears the target.
   */
  void clear_target();

  /**
   * The krpc::services::Trajectories::planned_direction(), corrected to steer towards the target.
   *
   * Suitable as the target direction of the auto-pilot.
   * @return The direction, or `null` without a target.
   * @param reference_frame The reference frame for the direction.
   */
  std::optional<std::tuple<double, double, double> > corrected_direction(SpaceCenter::ReferenceFrame reference_frame);

  /**
   * The patch of the trajectory that ends in an impact.
   * @return The patch, or `null` without an impact.
   */
  std::optional<Trajectories::Patch> impact_patch();

  /**
   * The position of the impact, or `null` without one.
   *
   * In a reference frame that rotates with the body, the position includes the
   * rotation of the body until the impact.
   * @param reference_frame The reference frame for the position.
   */
  std::optional<std::tuple<double, double, double> > impact_position(SpaceCenter::ReferenceFrame reference_frame);

  /**
   * The velocity at the impact, or `null` without one.
   *
   * In a reference frame that rotates with the body, the velocity includes the
   * rotation of the body until the impact.
   * @param reference_frame The reference frame for the velocity.
   */
  std::optional<std::tuple<double, double, double> > impact_velocity(SpaceCenter::ReferenceFrame reference_frame);

  /**
   * The patches of the trajectory.
   */
  std::vector<Trajectories::Patch> patches();

  /**
   * The direction that the descent profile sets for the vessel.
   * @return The direction, or `null` without a target.
   * @param reference_frame The reference frame for the direction.
   */
  std::optional<std::tuple<double, double, double> > planned_direction(SpaceCenter::ReferenceFrame reference_frame);

  /**
   * Sets the target.
   * @param reference_frame The reference frame for the position.
   * @param position The position of the target.
   * @param body The body of the target, by default the body the active vessel
   * orbits.
   */
  void set_target(SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::optional<SpaceCenter::CelestialBody> body);

  /**
   * The position of the target, or `null` without a target.
   * @param reference_frame The reference frame for the position.
   */
  std::optional<std::tuple<double, double, double> > target_position(SpaceCenter::ReferenceFrame reference_frame);

  /**
   * Updates the trajectory.
   */
  void update_trajectory();

  /**
   * Whether Trajectories updates the trajectory continuously.
   *
   * When `false`, krpc::services::Trajectories::update_trajectory() updates the trajectory.
   */
  bool always_update();

  /**
   * Whether Trajectories updates the trajectory continuously.
   *
   * When `false`, krpc::services::Trajectories::update_trajectory() updates the trajectory.
   */
  void set_always_update(bool value);

  /**
   * Whether Trajectories is available.
   */
  bool available();

  /**
   * The descent profile.
   */
  Trajectories::DescentProfile descent_profile();

  /**
   * The body of the target, or `null` without a target.
   */
  std::optional<SpaceCenter::CelestialBody> target_body();

  ::krpc::Stream<void> clear_target_stream();

  ::krpc::Stream<std::optional<std::tuple<double, double, double> >> corrected_direction_stream(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::Stream<std::optional<Trajectories::Patch>> impact_patch_stream();

  ::krpc::Stream<std::optional<std::tuple<double, double, double> >> impact_position_stream(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::Stream<std::optional<std::tuple<double, double, double> >> impact_velocity_stream(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::Stream<std::vector<Trajectories::Patch>> patches_stream();

  ::krpc::Stream<std::optional<std::tuple<double, double, double> >> planned_direction_stream(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::Stream<void> set_target_stream(SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::optional<SpaceCenter::CelestialBody> body);

  ::krpc::Stream<std::optional<std::tuple<double, double, double> >> target_position_stream(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::Stream<void> update_trajectory_stream();

  ::krpc::Stream<bool> always_update_stream();

  ::krpc::Stream<bool> available_stream();

  ::krpc::Stream<Trajectories::DescentProfile> descent_profile_stream();

  ::krpc::Stream<std::optional<SpaceCenter::CelestialBody>> target_body_stream();

  ::krpc::schema::ProcedureCall clear_target_call();

  ::krpc::schema::ProcedureCall corrected_direction_call(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::schema::ProcedureCall impact_patch_call();

  ::krpc::schema::ProcedureCall impact_position_call(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::schema::ProcedureCall impact_velocity_call(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::schema::ProcedureCall patches_call();

  ::krpc::schema::ProcedureCall planned_direction_call(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::schema::ProcedureCall set_target_call(SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::optional<SpaceCenter::CelestialBody> body);

  ::krpc::schema::ProcedureCall target_position_call(SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::schema::ProcedureCall update_trajectory_call();

  ::krpc::schema::ProcedureCall always_update_call();

  ::krpc::schema::ProcedureCall set_always_update_call(bool value);

  ::krpc::schema::ProcedureCall available_call();

  ::krpc::schema::ProcedureCall descent_profile_call();

  ::krpc::schema::ProcedureCall target_body_call();

  static ::krpc::schema::ProcedureCall clear_target_call_template();

  static ::krpc::schema::ProcedureCall corrected_direction_call_template();

  static ::krpc::schema::ProcedureCall impact_patch_call_template();

  static ::krpc::schema::ProcedureCall impact_position_call_template();

  static ::krpc::schema::ProcedureCall impact_velocity_call_template();

  static ::krpc::schema::ProcedureCall patches_call_template();

  static ::krpc::schema::ProcedureCall planned_direction_call_template();

  static ::krpc::schema::ProcedureCall set_target_call_template();

  static ::krpc::schema::ProcedureCall target_position_call_template();

  static ::krpc::schema::ProcedureCall update_trajectory_call_template();

  static ::krpc::schema::ProcedureCall always_update_call_template();

  static ::krpc::schema::ProcedureCall set_always_update_call_template();

  static ::krpc::schema::ProcedureCall available_call_template();

  static ::krpc::schema::ProcedureCall descent_profile_call_template();

  static ::krpc::schema::ProcedureCall target_body_call_template();

  /**
   * The descent profile, which sets the attitude of the vessel during the descent.
   *
   * Each node covers a band of altitude, as a percentage of the height of the atmosphere.
   * A body without an atmosphere uses krpc::services::Trajectories::DescentProfile::final_approach() throughout.
   */
  class DescentProfile : public ::krpc::RemoteObject<DescentProfile> {
   public:
    DescentProfile();
    DescentProfile(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Sets every node to an angle of attack, and saves the descent profile.
     * @param connection A connection object.
     * @param aoa The angle of attack in degrees. The default, 180, is retrograde.
     */
    static void reset(::krpc::Connection& connection, double aoa);

    /**
     * Saves the descent profile to the active vessel.
     *
     * A change to a node applies without saving. Saving keeps it in the saved game.
     */
    static void save(::krpc::Connection& connection);

    /**
     * The node for atmospheric entry, from 50% to 100% of the height of the atmosphere.
     */
    Trajectories::DescentProfileNode entry();

    /**
     * The node for the final approach, below 5% of the height of the atmosphere.
     */
    Trajectories::DescentProfileNode final_approach();

    /**
     * The node for high altitude, from 25% to 50% of the height of the atmosphere.
     */
    Trajectories::DescentProfileNode high_altitude();

    /**
     * The node for low altitude, from 5% to 25% of the height of the atmosphere.
     */
    Trajectories::DescentProfileNode low_altitude();

    static ::krpc::Stream<void> reset_stream(::krpc::Connection& connection, double aoa);

    static ::krpc::Stream<void> save_stream(::krpc::Connection& connection);

    ::krpc::Stream<Trajectories::DescentProfileNode> entry_stream();

    ::krpc::Stream<Trajectories::DescentProfileNode> final_approach_stream();

    ::krpc::Stream<Trajectories::DescentProfileNode> high_altitude_stream();

    ::krpc::Stream<Trajectories::DescentProfileNode> low_altitude_stream();

    static ::krpc::schema::ProcedureCall reset_call(::krpc::Connection& connection, double aoa);

    static ::krpc::schema::ProcedureCall save_call(::krpc::Connection& connection);

    ::krpc::schema::ProcedureCall entry_call();

    ::krpc::schema::ProcedureCall final_approach_call();

    ::krpc::schema::ProcedureCall high_altitude_call();

    ::krpc::schema::ProcedureCall low_altitude_call();

    static ::krpc::schema::ProcedureCall reset_call_template();

    static ::krpc::schema::ProcedureCall save_call_template();

    static ::krpc::schema::ProcedureCall entry_call_template();

    static ::krpc::schema::ProcedureCall final_approach_call_template();

    static ::krpc::schema::ProcedureCall high_altitude_call_template();

    static ::krpc::schema::ProcedureCall low_altitude_call_template();

    /**
     * The static methods of Trajectories::DescentProfile, bound to a connection.
     */
    class Bound {
     public:
      explicit Bound(const ::krpc::Connection& connection);

      /**
       * Sets every node to an angle of attack, and saves the descent profile.
       * @param aoa The angle of attack in degrees. The default, 180, is retrograde.
       */
      void reset(double aoa) const;

      /**
       * Saves the descent profile to the active vessel.
       *
       * A change to a node applies without saving. Saving keeps it in the saved game.
       */
      void save() const;

     private:
      mutable ::krpc::Connection _connection;
    };

    /**
     * Binds the static methods of Trajectories::DescentProfile to a connection.
     * @param connection The connection the methods are called on.
     * @return The bound methods.
     */
    static Bound bind(const ::krpc::Connection& connection);
  };

  /**
   * A node of the descent profile.
   */
  class DescentProfileNode : public ::krpc::RemoteObject<DescentProfileNode> {
   public:
    DescentProfileNode();
    DescentProfileNode(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The angle in degrees, from -180 to 180.
     *
     * krpc::services::Trajectories::DescentProfileNode::mode() sets what the angle is measured from. The default, 180, is
     * retrograde.
     */
    double angle();

    /**
     * The angle in degrees, from -180 to 180.
     *
     * krpc::services::Trajectories::DescentProfileNode::mode() sets what the angle is measured from. The default, 180, is
     * retrograde.
     */
    void set_angle(double value);

    /**
     * Whether krpc::services::Trajectories::DescentProfileNode::angle() is the angle of attack or the angle from the horizon.
     */
    Trajectories::DescentProfileMode mode();

    /**
     * Whether krpc::services::Trajectories::DescentProfileNode::angle() is the angle of attack or the angle from the horizon.
     */
    void set_mode(Trajectories::DescentProfileMode value);

    ::krpc::Stream<double> angle_stream();

    ::krpc::Stream<Trajectories::DescentProfileMode> mode_stream();

    ::krpc::schema::ProcedureCall angle_call();

    ::krpc::schema::ProcedureCall set_angle_call(double value);

    ::krpc::schema::ProcedureCall mode_call();

    ::krpc::schema::ProcedureCall set_mode_call(Trajectories::DescentProfileMode value);

    static ::krpc::schema::ProcedureCall angle_call_template();

    static ::krpc::schema::ProcedureCall set_angle_call_template();

    static ::krpc::schema::ProcedureCall mode_call_template();

    static ::krpc::schema::ProcedureCall set_mode_call_template();
  };

  /**
   * A patch of the trajectory, at its position in krpc::services::Trajectories::patches().
   *
   * Trajectories computes the trajectory again as the vessel flies, and the patch reads
   * the latest one. Throws an exception if the trajectory has fewer patches.
   */
  class Patch : public ::krpc::RemoteObject<Patch> {
   public:
    Patch();
    Patch(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The points of an atmospheric patch, or `null` for a patch in space.
     *
     * Each point is a tuple `(ut, x, y, z)`. In a reference frame that rotates with
     * krpc::services::Trajectories::Patch::body(), the positions include the rotation of the body until each point.
     * @param reference_frame The reference frame for the positions.
     */
    std::optional<std::vector<std::tuple<double, double, double, double>> > atmospheric_trajectory(SpaceCenter::ReferenceFrame reference_frame);

    /**
     * The position of the impact, or `null` without one.
     *
     * In a reference frame that rotates with krpc::services::Trajectories::Patch::body(), the position includes
     * the rotation of the body until the impact.
     * @param reference_frame The reference frame for the position.
     */
    std::optional<std::tuple<double, double, double> > position(SpaceCenter::ReferenceFrame reference_frame);

    /**
     * The velocity at the impact, or `null` without one.
     *
     * In a reference frame that rotates with krpc::services::Trajectories::Patch::body(), the velocity includes
     * the rotation of the body until the impact.
     * @param reference_frame The reference frame for the velocity.
     */
    std::optional<std::tuple<double, double, double> > velocity(SpaceCenter::ReferenceFrame reference_frame);

    /**
     * Whether the patch is inside an atmosphere.
     */
    bool atmospheric();

    /**
     * The celestial body that the patch is relative to.
     */
    SpaceCenter::CelestialBody body();

    /**
     * The universal time at the end of the patch, in seconds.
     *
     * For a patch that ends in an impact, this is the time of the impact.
     */
    double end_ut();

    /**
     * The orbit of a patch in space, or `null` for an atmospheric patch.
     */
    std::optional<SpaceCenter::Orbit> orbital_trajectory();

    /**
     * The universal time at the start of the patch, in seconds.
     */
    double start_ut();

    ::krpc::Stream<std::optional<std::vector<std::tuple<double, double, double, double>> >> atmospheric_trajectory_stream(SpaceCenter::ReferenceFrame reference_frame);

    ::krpc::Stream<std::optional<std::tuple<double, double, double> >> position_stream(SpaceCenter::ReferenceFrame reference_frame);

    ::krpc::Stream<std::optional<std::tuple<double, double, double> >> velocity_stream(SpaceCenter::ReferenceFrame reference_frame);

    ::krpc::Stream<bool> atmospheric_stream();

    ::krpc::Stream<SpaceCenter::CelestialBody> body_stream();

    ::krpc::Stream<double> end_ut_stream();

    ::krpc::Stream<std::optional<SpaceCenter::Orbit>> orbital_trajectory_stream();

    ::krpc::Stream<double> start_ut_stream();

    ::krpc::schema::ProcedureCall atmospheric_trajectory_call(SpaceCenter::ReferenceFrame reference_frame);

    ::krpc::schema::ProcedureCall position_call(SpaceCenter::ReferenceFrame reference_frame);

    ::krpc::schema::ProcedureCall velocity_call(SpaceCenter::ReferenceFrame reference_frame);

    ::krpc::schema::ProcedureCall atmospheric_call();

    ::krpc::schema::ProcedureCall body_call();

    ::krpc::schema::ProcedureCall end_ut_call();

    ::krpc::schema::ProcedureCall orbital_trajectory_call();

    ::krpc::schema::ProcedureCall start_ut_call();

    static ::krpc::schema::ProcedureCall atmospheric_trajectory_call_template();

    static ::krpc::schema::ProcedureCall position_call_template();

    static ::krpc::schema::ProcedureCall velocity_call_template();

    static ::krpc::schema::ProcedureCall atmospheric_call_template();

    static ::krpc::schema::ProcedureCall body_call_template();

    static ::krpc::schema::ProcedureCall end_ut_call_template();

    static ::krpc::schema::ProcedureCall orbital_trajectory_call_template();

    static ::krpc::schema::ProcedureCall start_ut_call_template();
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::Trajectories::DescentProfileMode& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::Trajectories::DescentProfileMode& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::Trajectories::DescentProfileMode>(x);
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

inline Trajectories::Trajectories(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline void Trajectories::clear_target() {
  this->_connection.invoke("Trajectories", "ClearTarget", {}, ::krpc::Connection::Returns::value);
}

inline std::optional<std::tuple<double, double, double> > Trajectories::corrected_direction(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Trajectories", "CorrectedDirection", _args, ::krpc::Connection::Returns::value);
  std::optional<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<Trajectories::Patch> Trajectories::impact_patch() {
  auto _data = this->_connection.invoke("Trajectories", "ImpactPatch", {}, ::krpc::Connection::Returns::value);
  std::optional<Trajectories::Patch> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<std::tuple<double, double, double> > Trajectories::impact_position(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Trajectories", "ImpactPosition", _args, ::krpc::Connection::Returns::value);
  std::optional<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<std::tuple<double, double, double> > Trajectories::impact_velocity(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Trajectories", "ImpactVelocity", _args, ::krpc::Connection::Returns::value);
  std::optional<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<Trajectories::Patch> Trajectories::patches() {
  auto _data = this->_connection.invoke("Trajectories", "Patches", {}, ::krpc::Connection::Returns::value);
  std::vector<Trajectories::Patch> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<std::tuple<double, double, double> > Trajectories::planned_direction(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Trajectories", "PlannedDirection", _args, ::krpc::Connection::Returns::value);
  std::optional<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Trajectories::set_target(SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::optional<SpaceCenter::CelestialBody> body = std::optional<SpaceCenter::CelestialBody>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(body));
  this->_connection.invoke("Trajectories", "SetTarget", _args, ::krpc::Connection::Returns::value);
}

inline std::optional<std::tuple<double, double, double> > Trajectories::target_position(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Trajectories", "TargetPosition", _args, ::krpc::Connection::Returns::value);
  std::optional<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Trajectories::update_trajectory() {
  this->_connection.invoke("Trajectories", "UpdateTrajectory", {}, ::krpc::Connection::Returns::value);
}

inline bool Trajectories::always_update() {
  auto _data = this->_connection.invoke("Trajectories", "get_AlwaysUpdate", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Trajectories::set_always_update(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Trajectories", "set_AlwaysUpdate", _args, ::krpc::Connection::Returns::value);
}

inline bool Trajectories::available() {
  auto _data = this->_connection.invoke("Trajectories", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Trajectories::DescentProfile Trajectories::descent_profile() {
  auto _data = this->_connection.invoke("Trajectories", "get_DescentProfile", {}, ::krpc::Connection::Returns::value);
  Trajectories::DescentProfile _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<SpaceCenter::CelestialBody> Trajectories::target_body() {
  auto _data = this->_connection.invoke("Trajectories", "get_TargetBody", {}, ::krpc::Connection::Returns::value);
  std::optional<SpaceCenter::CelestialBody> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<void> Trajectories::clear_target_stream() {
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Trajectories", "ClearTarget"));
}

inline ::krpc::Stream<std::optional<std::tuple<double, double, double> >> Trajectories::corrected_direction_stream(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<std::optional<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Trajectories", "CorrectedDirection", _args));
}

inline ::krpc::Stream<std::optional<Trajectories::Patch>> Trajectories::impact_patch_stream() {
  return ::krpc::Stream<std::optional<Trajectories::Patch>>(this->_connection, this->_connection.build_call("Trajectories", "ImpactPatch"));
}

inline ::krpc::Stream<std::optional<std::tuple<double, double, double> >> Trajectories::impact_position_stream(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<std::optional<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Trajectories", "ImpactPosition", _args));
}

inline ::krpc::Stream<std::optional<std::tuple<double, double, double> >> Trajectories::impact_velocity_stream(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<std::optional<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Trajectories", "ImpactVelocity", _args));
}

inline ::krpc::Stream<std::vector<Trajectories::Patch>> Trajectories::patches_stream() {
  return ::krpc::Stream<std::vector<Trajectories::Patch>>(this->_connection, this->_connection.build_call("Trajectories", "Patches"));
}

inline ::krpc::Stream<std::optional<std::tuple<double, double, double> >> Trajectories::planned_direction_stream(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<std::optional<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Trajectories", "PlannedDirection", _args));
}

inline ::krpc::Stream<void> Trajectories::set_target_stream(SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::optional<SpaceCenter::CelestialBody> body = std::optional<SpaceCenter::CelestialBody>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(body));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Trajectories", "SetTarget", _args));
}

inline ::krpc::Stream<std::optional<std::tuple<double, double, double> >> Trajectories::target_position_stream(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<std::optional<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Trajectories", "TargetPosition", _args));
}

inline ::krpc::Stream<void> Trajectories::update_trajectory_stream() {
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Trajectories", "UpdateTrajectory"));
}

inline ::krpc::Stream<bool> Trajectories::always_update_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Trajectories", "get_AlwaysUpdate"));
}

inline ::krpc::Stream<bool> Trajectories::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Trajectories", "get_Available"));
}

inline ::krpc::Stream<Trajectories::DescentProfile> Trajectories::descent_profile_stream() {
  return ::krpc::Stream<Trajectories::DescentProfile>(this->_connection, this->_connection.build_call("Trajectories", "get_DescentProfile"));
}

inline ::krpc::Stream<std::optional<SpaceCenter::CelestialBody>> Trajectories::target_body_stream() {
  return ::krpc::Stream<std::optional<SpaceCenter::CelestialBody>>(this->_connection, this->_connection.build_call("Trajectories", "get_TargetBody"));
}

inline ::krpc::schema::ProcedureCall Trajectories::clear_target_call() {
  return this->_connection.build_call("Trajectories", "ClearTarget");
}

inline ::krpc::schema::ProcedureCall Trajectories::corrected_direction_call(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Trajectories", "CorrectedDirection", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::impact_patch_call() {
  return this->_connection.build_call("Trajectories", "ImpactPatch");
}

inline ::krpc::schema::ProcedureCall Trajectories::impact_position_call(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Trajectories", "ImpactPosition", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::impact_velocity_call(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Trajectories", "ImpactVelocity", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::patches_call() {
  return this->_connection.build_call("Trajectories", "Patches");
}

inline ::krpc::schema::ProcedureCall Trajectories::planned_direction_call(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Trajectories", "PlannedDirection", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::set_target_call(SpaceCenter::ReferenceFrame reference_frame, std::tuple<double, double, double> position, std::optional<SpaceCenter::CelestialBody> body = std::optional<SpaceCenter::CelestialBody>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(body));
  return this->_connection.build_call("Trajectories", "SetTarget", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::target_position_call(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Trajectories", "TargetPosition", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::update_trajectory_call() {
  return this->_connection.build_call("Trajectories", "UpdateTrajectory");
}

inline ::krpc::schema::ProcedureCall Trajectories::always_update_call() {
  return this->_connection.build_call("Trajectories", "get_AlwaysUpdate");
}

inline ::krpc::schema::ProcedureCall Trajectories::set_always_update_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Trajectories", "set_AlwaysUpdate", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::available_call() {
  return this->_connection.build_call("Trajectories", "get_Available");
}

inline ::krpc::schema::ProcedureCall Trajectories::descent_profile_call() {
  return this->_connection.build_call("Trajectories", "get_DescentProfile");
}

inline ::krpc::schema::ProcedureCall Trajectories::target_body_call() {
  return this->_connection.build_call("Trajectories", "get_TargetBody");
}

inline ::krpc::schema::ProcedureCall Trajectories::clear_target_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "ClearTarget");
}

inline ::krpc::schema::ProcedureCall Trajectories::corrected_direction_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "CorrectedDirection");
}

inline ::krpc::schema::ProcedureCall Trajectories::impact_patch_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "ImpactPatch");
}

inline ::krpc::schema::ProcedureCall Trajectories::impact_position_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "ImpactPosition");
}

inline ::krpc::schema::ProcedureCall Trajectories::impact_velocity_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "ImpactVelocity");
}

inline ::krpc::schema::ProcedureCall Trajectories::patches_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patches");
}

inline ::krpc::schema::ProcedureCall Trajectories::planned_direction_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "PlannedDirection");
}

inline ::krpc::schema::ProcedureCall Trajectories::set_target_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "SetTarget");
}

inline ::krpc::schema::ProcedureCall Trajectories::target_position_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "TargetPosition");
}

inline ::krpc::schema::ProcedureCall Trajectories::update_trajectory_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "UpdateTrajectory");
}

inline ::krpc::schema::ProcedureCall Trajectories::always_update_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "get_AlwaysUpdate");
}

inline ::krpc::schema::ProcedureCall Trajectories::set_always_update_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "set_AlwaysUpdate");
}

inline ::krpc::schema::ProcedureCall Trajectories::available_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "get_Available");
}

inline ::krpc::schema::ProcedureCall Trajectories::descent_profile_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "get_DescentProfile");
}

inline ::krpc::schema::ProcedureCall Trajectories::target_body_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "get_TargetBody");
}

inline Trajectories::DescentProfile::DescentProfile():
  RemoteObject("Trajectories::DescentProfile") {}

inline Trajectories::DescentProfile::DescentProfile(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Trajectories::DescentProfile", id) {}

inline Trajectories::DescentProfileNode Trajectories::DescentProfile::entry() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "DescentProfile_get_Entry", _args, ::krpc::Connection::Returns::value);
  Trajectories::DescentProfileNode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Trajectories::DescentProfileNode Trajectories::DescentProfile::final_approach() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "DescentProfile_get_FinalApproach", _args, ::krpc::Connection::Returns::value);
  Trajectories::DescentProfileNode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Trajectories::DescentProfileNode Trajectories::DescentProfile::high_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "DescentProfile_get_HighAltitude", _args, ::krpc::Connection::Returns::value);
  Trajectories::DescentProfileNode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline Trajectories::DescentProfileNode Trajectories::DescentProfile::low_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "DescentProfile_get_LowAltitude", _args, ::krpc::Connection::Returns::value);
  Trajectories::DescentProfileNode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Trajectories::DescentProfile::reset(::krpc::Connection& _connection, double aoa = 180.0) {
    std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(aoa));
  _connection.invoke("Trajectories", "DescentProfile_static_Reset", _args, ::krpc::Connection::Returns::value);
}

inline void Trajectories::DescentProfile::save(::krpc::Connection& _connection) {
  _connection.invoke("Trajectories", "DescentProfile_static_Save", {}, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<Trajectories::DescentProfileNode> Trajectories::DescentProfile::entry_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<Trajectories::DescentProfileNode>(this->_connection, this->_connection.build_call("Trajectories", "DescentProfile_get_Entry", _args));
}

inline ::krpc::Stream<Trajectories::DescentProfileNode> Trajectories::DescentProfile::final_approach_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<Trajectories::DescentProfileNode>(this->_connection, this->_connection.build_call("Trajectories", "DescentProfile_get_FinalApproach", _args));
}

inline ::krpc::Stream<Trajectories::DescentProfileNode> Trajectories::DescentProfile::high_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<Trajectories::DescentProfileNode>(this->_connection, this->_connection.build_call("Trajectories", "DescentProfile_get_HighAltitude", _args));
}

inline ::krpc::Stream<Trajectories::DescentProfileNode> Trajectories::DescentProfile::low_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<Trajectories::DescentProfileNode>(this->_connection, this->_connection.build_call("Trajectories", "DescentProfile_get_LowAltitude", _args));
}

inline ::krpc::Stream<void> Trajectories::DescentProfile::reset_stream(::krpc::Connection& _connection, double aoa = 180.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(aoa));
  return ::krpc::Stream<void>(_connection, _connection.build_call("Trajectories", "DescentProfile_static_Reset", _args));
}

inline ::krpc::Stream<void> Trajectories::DescentProfile::save_stream(::krpc::Connection& _connection) {
  return ::krpc::Stream<void>(_connection, _connection.build_call("Trajectories", "DescentProfile_static_Save"));
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::entry_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "DescentProfile_get_Entry", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::final_approach_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "DescentProfile_get_FinalApproach", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::high_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "DescentProfile_get_HighAltitude", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::low_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "DescentProfile_get_LowAltitude", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::reset_call(::krpc::Connection& _connection, double aoa = 180.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(aoa));
  return _connection.build_call("Trajectories", "DescentProfile_static_Reset", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::save_call(::krpc::Connection& _connection) {
  return _connection.build_call("Trajectories", "DescentProfile_static_Save");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::reset_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfile_static_Reset");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::save_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfile_static_Save");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::entry_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfile_get_Entry");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::final_approach_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfile_get_FinalApproach");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::high_altitude_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfile_get_HighAltitude");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfile::low_altitude_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfile_get_LowAltitude");
}

inline Trajectories::DescentProfile::Bound::Bound(const ::krpc::Connection& connection):
  _connection(connection) {}

inline void Trajectories::DescentProfile::Bound::reset(double aoa = 180.0) const {
  Trajectories::DescentProfile::reset(_connection, aoa);
}

inline void Trajectories::DescentProfile::Bound::save() const {
  Trajectories::DescentProfile::save(_connection);
}

inline Trajectories::DescentProfile::Bound Trajectories::DescentProfile::bind(const ::krpc::Connection& connection) {
  return Bound(connection);
}

inline Trajectories::DescentProfileNode::DescentProfileNode():
  RemoteObject("Trajectories::DescentProfileNode") {}

inline Trajectories::DescentProfileNode::DescentProfileNode(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Trajectories::DescentProfileNode", id) {}

inline double Trajectories::DescentProfileNode::angle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "DescentProfileNode_get_Angle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Trajectories::DescentProfileNode::set_angle(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Trajectories", "DescentProfileNode_set_Angle", _args, ::krpc::Connection::Returns::value);
}

inline Trajectories::DescentProfileMode Trajectories::DescentProfileNode::mode() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "DescentProfileNode_get_Mode", _args, ::krpc::Connection::Returns::value);
  Trajectories::DescentProfileMode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Trajectories::DescentProfileNode::set_mode(Trajectories::DescentProfileMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Trajectories", "DescentProfileNode_set_Mode", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<double> Trajectories::DescentProfileNode::angle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Trajectories", "DescentProfileNode_get_Angle", _args));
}

inline ::krpc::Stream<Trajectories::DescentProfileMode> Trajectories::DescentProfileNode::mode_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<Trajectories::DescentProfileMode>(this->_connection, this->_connection.build_call("Trajectories", "DescentProfileNode_get_Mode", _args));
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfileNode::angle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "DescentProfileNode_get_Angle", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfileNode::set_angle_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Trajectories", "DescentProfileNode_set_Angle", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfileNode::mode_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "DescentProfileNode_get_Mode", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfileNode::set_mode_call(Trajectories::DescentProfileMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Trajectories", "DescentProfileNode_set_Mode", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfileNode::angle_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfileNode_get_Angle");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfileNode::set_angle_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfileNode_set_Angle");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfileNode::mode_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfileNode_get_Mode");
}

inline ::krpc::schema::ProcedureCall Trajectories::DescentProfileNode::set_mode_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "DescentProfileNode_set_Mode");
}

inline Trajectories::Patch::Patch():
  RemoteObject("Trajectories::Patch") {}

inline Trajectories::Patch::Patch(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "Trajectories::Patch", id) {}

inline std::optional<std::vector<std::tuple<double, double, double, double>> > Trajectories::Patch::atmospheric_trajectory(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Trajectories", "Patch_AtmosphericTrajectory", _args, ::krpc::Connection::Returns::value);
  std::optional<std::vector<std::tuple<double, double, double, double>> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<std::tuple<double, double, double> > Trajectories::Patch::position(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Trajectories", "Patch_Position", _args, ::krpc::Connection::Returns::value);
  std::optional<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<std::tuple<double, double, double> > Trajectories::Patch::velocity(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Trajectories", "Patch_Velocity", _args, ::krpc::Connection::Returns::value);
  std::optional<std::tuple<double, double, double> > _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool Trajectories::Patch::atmospheric() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "Patch_get_Atmospheric", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::CelestialBody Trajectories::Patch::body() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "Patch_get_Body", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::CelestialBody _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double Trajectories::Patch::end_ut() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "Patch_get_EndUT", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<SpaceCenter::Orbit> Trajectories::Patch::orbital_trajectory() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "Patch_get_OrbitalTrajectory", _args, ::krpc::Connection::Returns::value);
  std::optional<SpaceCenter::Orbit> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double Trajectories::Patch::start_ut() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("Trajectories", "Patch_get_StartUT", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::optional<std::vector<std::tuple<double, double, double, double>> >> Trajectories::Patch::atmospheric_trajectory_stream(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<std::optional<std::vector<std::tuple<double, double, double, double>> >>(this->_connection, this->_connection.build_call("Trajectories", "Patch_AtmosphericTrajectory", _args));
}

inline ::krpc::Stream<std::optional<std::tuple<double, double, double> >> Trajectories::Patch::position_stream(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<std::optional<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Trajectories", "Patch_Position", _args));
}

inline ::krpc::Stream<std::optional<std::tuple<double, double, double> >> Trajectories::Patch::velocity_stream(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<std::optional<std::tuple<double, double, double> >>(this->_connection, this->_connection.build_call("Trajectories", "Patch_Velocity", _args));
}

inline ::krpc::Stream<bool> Trajectories::Patch::atmospheric_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Trajectories", "Patch_get_Atmospheric", _args));
}

inline ::krpc::Stream<SpaceCenter::CelestialBody> Trajectories::Patch::body_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::CelestialBody>(this->_connection, this->_connection.build_call("Trajectories", "Patch_get_Body", _args));
}

inline ::krpc::Stream<double> Trajectories::Patch::end_ut_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Trajectories", "Patch_get_EndUT", _args));
}

inline ::krpc::Stream<std::optional<SpaceCenter::Orbit>> Trajectories::Patch::orbital_trajectory_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::optional<SpaceCenter::Orbit>>(this->_connection, this->_connection.build_call("Trajectories", "Patch_get_OrbitalTrajectory", _args));
}

inline ::krpc::Stream<double> Trajectories::Patch::start_ut_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Trajectories", "Patch_get_StartUT", _args));
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::atmospheric_trajectory_call(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Trajectories", "Patch_AtmosphericTrajectory", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::position_call(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Trajectories", "Patch_Position", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::velocity_call(SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Trajectories", "Patch_Velocity", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::atmospheric_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "Patch_get_Atmospheric", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::body_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "Patch_get_Body", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::end_ut_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "Patch_get_EndUT", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::orbital_trajectory_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "Patch_get_OrbitalTrajectory", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::start_ut_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("Trajectories", "Patch_get_StartUT", _args);
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::atmospheric_trajectory_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patch_AtmosphericTrajectory");
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::position_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patch_Position");
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::velocity_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patch_Velocity");
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::atmospheric_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patch_get_Atmospheric");
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::body_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patch_get_Body");
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::end_ut_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patch_get_EndUT");
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::orbital_trajectory_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patch_get_OrbitalTrajectory");
}

inline ::krpc::schema::ProcedureCall Trajectories::Patch::start_ut_call_template() {
  return ::krpc::Connection::build_call("Trajectories", "Patch_get_StartUT");
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
