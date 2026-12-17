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

class Debug : public ::krpc::RemoteService {
 public:
  explicit Debug(const ::krpc::Connection& connection);

  /**
   * Exert a constant force on a part, acting at the given position.
   * @return An object that can be used to remove or modify the force.
   * @param part The part to apply the force to.
   * @param force A vector pointing in the direction that the force acts,
   * with its magnitude equal to the strength of the force in Newtons.
   * @param position The position at which the force acts, as a vector.
   * @param reference_frame The reference frame that the
   * force and position are in.
   *
   * The force is removed when the client that added it disconnects.
   */
  SpaceCenter::Force add_force(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame);

  /**
   * Rotate a vessel about the given axis, in its own reference frame, by the given angle.
   * @param angle Angle to rotate by, in degrees.
   * @param axis Axis to rotate about.
   * @param vessel Vessel to rotate. Defaults to the active vessel.
   */
  void apply_rotation(double angle, std::tuple<double, double, double> axis, std::optional<SpaceCenter::Vessel> vessel);

  /**
   * Fill every resource tank on a vessel to its maximum capacity.
   * @param vessel Vessel to fill. Defaults to the active vessel.
   */
  void fill_all_resources(std::optional<SpaceCenter::Vessel> vessel);

  /**
   * Fill the tanks of a single resource on a vessel to their maximum capacity.
   * @param resource_name Name of the resource to fill, for example
   * `"LiquidFuel"`.
   * @param vessel Vessel to fill. Defaults to the active vessel.
   */
  void fill_resources(std::string resource_name, std::optional<SpaceCenter::Vessel> vessel);

  /**
   * Exert an instantaneous force on a part, acting at the given position.
   * @param part The part to apply the force to.
   * @param force A vector pointing in the direction that the force acts,
   * with its magnitude equal to the strength of the force in Newtons.
   * @param position The position at which the force acts, as a vector.
   * @param reference_frame The reference frame that the
   * force and position are in.
   *
   * The force is applied instantaneously in a single physics update.
   */
  void instantaneous_force(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame);

  /**
   * Raise every kerbal in the roster to the highest experience level.
   */
  void max_kerbal_experience();

  /**
   * Set the angular velocity of a vessel, expressed in the given reference frame. Pass a
   * zero vector to stop the vessel rotating.
   *
   * The whole vessel is put into a rigid rotation about its center of mass, so it spins in
   * place rather than shearing apart or translating.
   * @param angular_velocity Angular velocity, in rad/s. The direction
   * is the axis of rotation and the magnitude is the rate.
   * @param reference_frame Reference frame the angular velocity is in. Defaults to
   * the vessel's surface reference frame.
   * @param vessel Vessel to rotate. Defaults to the active vessel.
   */
  void set_angular_velocity(std::tuple<double, double, double> angular_velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  /**
   * Move the active vessel onto a circular orbit around a body.
   * @param body Body to orbit.
   * @param altitude Altitude of the orbit, in meters above sea level.
   */
  void set_circular_orbit(SpaceCenter::CelestialBody body, double altitude);

  /**
   * Point a vessel along the given direction in the given reference frame, and stop it
   * rotating. This is krpc::services::Debug::set_pitch_heading_roll() with a pointing vector instead
   * of a pitch and heading, matching the attitude the autopilot holds for the same
   * target direction and roll.
   * @param direction Direction to point the nose of the vessel in.
   * @param roll Target roll, in degrees, or `NaN` to leave the roll
   * uncontrolled.
   * @param reference_frame Reference frame the direction and roll are in. Defaults
   * to the vessel's surface reference frame.
   * @param vessel Vessel to rotate. Defaults to the active vessel.
   */
  void set_direction(std::tuple<double, double, double> direction, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  /**
   * Place the active vessel in atmospheric flight over the given point: at the given altitude
   * and airspeed, pointing along the given heading at the given pitch and roll, and
   * let physics resume so that it is flying. Use this to set up an in-air scenario
   * without flying the craft up from the runway.
   *
   * The pitch, heading and roll match those reported by the vessel's
   * krpc::services::SpaceCenter::Flight.
   * @param body Body to fly over.
   * @param latitude Latitude in degrees.
   * @param longitude Longitude in degrees.
   * @param altitude Altitude in meters above sea level.
   * @param speed Airspeed in m/s, relative to the surface.
   * @param heading Compass heading to point along, in degrees (90 is east).
   * @param pitch Pitch above the horizon, in degrees. Defaults to 0 (level).
   * @param roll Roll, in degrees. Defaults to 0 (wings level).
   * @param angle_of_attack Angle of attack in degrees: how far the airspeed vector sits
   * below the nose, in the pitch plane. 0 (the default) puts the airspeed along the nose;
   * a positive value gives a nose-up attitude relative to the flight path, so the
   * flight-path angle is pitch minus this.
   */
  void set_flight(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude, double speed, double heading, double pitch, double roll, double angle_of_attack);

  /**
   * Place the active vessel on the surface of a body at the given latitude and longitude,
   * and wait for it to come to rest.
   * @param body Body to land on.
   * @param latitude Latitude in degrees.
   * @param longitude Longitude in degrees.
   * @param altitude Height above the terrain to settle at, in meters.
   * Defaults to 0, resting on the surface.
   */
  void set_landed(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude);

  /**
   * Move the active vessel onto the orbit with the given orbital elements. The angles use
   * the same units and conventions as krpc::services::SpaceCenter::Orbit.
   * @param body Body to orbit.
   * @param semi_major_axis Semi-major axis of the orbit, in meters.
   * @param eccentricity Eccentricity of the orbit.
   * @param inclination Inclination of the orbit, in radians.
   * @param longitude_of_ascending_node Longitude of the ascending node, in radians.
   * @param argument_of_periapsis Argument of periapsis, in radians.
   * @param mean_anomaly_at_epoch Mean anomaly at epoch, in radians.
   * @param epoch Universal time of the epoch, in seconds.
   */
  void set_orbit(SpaceCenter::CelestialBody body, double semi_major_axis, double eccentricity, double inclination, double longitude_of_ascending_node, double argument_of_periapsis, double mean_anomaly_at_epoch, double epoch);

  /**
   * Set the attitude of a vessel to the given pitch, heading and roll in the given
   * reference frame, and stop it rotating. Lets a script start from a fixed, still
   * pose without first flying the autopilot there.
   *
   * The angles match those reported by the vessel's
   * krpc::services::SpaceCenter::Flight.
   * @param pitch Target pitch, in degrees.
   * @param heading Target heading, in degrees.
   * @param roll Target roll, in degrees.
   * @param reference_frame Reference frame the angles are in. Defaults to the
   * vessel's surface reference frame.
   * @param vessel Vessel to rotate. Defaults to the active vessel.
   */
  void set_pitch_heading_roll(double pitch, double heading, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  /**
   * Move the active vessel to the given position, leaving its velocity as it is. To put it
   * alongside another vessel, pass a position in that vessel's reference frame.
   *
   * This is the inverse of krpc::services::SpaceCenter::Vessel::position() in the same
   * reference frame.
   * @param position Position of the vessel's center of mass, in meters.
   * @param reference_frame Reference frame the position is in. Defaults to the
   * reference frame of the body being orbited.
   */
  void set_position(std::tuple<double, double, double> position, std::optional<SpaceCenter::ReferenceFrame> reference_frame);

  /**
   * Set the velocity of the active vessel, leaving it where it is. The vessel is moved onto the
   * orbit that passes through its current position at the new velocity, so this works
   * in orbit and in the atmosphere alike.
   *
   * This is the inverse of krpc::services::SpaceCenter::Vessel::velocity() in the same
   * reference frame.
   * @param velocity Velocity in m/s.
   * @param reference_frame Reference frame the velocity is in. Defaults to the
   * reference frame of the body being orbited, which rotates with it, so a zero velocity
   * leaves the vessel at rest relative to the ground.
   */
  void set_velocity(std::tuple<double, double, double> velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame);

  /**
   * Research every node in the technology tree and purchase every part in it.
   * Only available in career and science mode.
   */
  void unlock_technology_tree();

  /**
   * Upgrade every building at the space center to its highest level.
   * Only available in career mode.
   */
  void upgrade_facilities();

  /**
   * Whether parts may be placed so that they intersect one another in the editor.
   */
  bool allow_part_clipping();

  /**
   * Whether parts may be placed so that they intersect one another in the editor.
   */
  void set_allow_part_clipping(bool value);

  /**
   * Whether biome boundaries are drawn on the surface of bodies.
   */
  bool biomes_visible();

  /**
   * Whether biome boundaries are drawn on the surface of bodies.
   */
  void set_biomes_visible(bool value);

  /**
   * The number of funds the player has. Only available in career mode.
   */
  double funds();

  /**
   * The number of funds the player has. Only available in career mode.
   */
  void set_funds(double value);

  /**
   * Multiplier applied to the force of gravity on every vessel. 1 is normal gravity,
   * 0 is weightlessness.
   */
  double gravity_multiplier();

  /**
   * Multiplier applied to the force of gravity on every vessel. 1 is normal gravity,
   * 0 is weightlessness.
   */
  void set_gravity_multiplier(double value);

  /**
   * Whether contracts are offered regardless of the agency mindset that normally
   * restricts which ones appear.
   */
  bool ignore_agency_mindset_on_contracts();

  /**
   * Whether contracts are offered regardless of the agency mindset that normally
   * restricts which ones appear.
   */
  void set_ignore_agency_mindset_on_contracts(bool value);

  /**
   * Whether EVA construction may move parts heavier than a kerbal can normally carry.
   */
  bool ignore_eva_construction_mass_limit();

  /**
   * Whether EVA construction may move parts heavier than a kerbal can normally carry.
   */
  void set_ignore_eva_construction_mass_limit(bool value);

  /**
   * Whether a kerbal's inventory may hold more than its slot and mass limits allow.
   */
  bool ignore_kerbal_inventory_limits();

  /**
   * Whether a kerbal's inventory may hold more than its slot and mass limits allow.
   */
  void set_ignore_kerbal_inventory_limits(bool value);

  /**
   * Whether parts survive temperatures above their maximum, instead of exploding.
   */
  bool ignore_max_temperature();

  /**
   * Whether parts survive temperatures above their maximum, instead of exploding.
   */
  void set_ignore_max_temperature(bool value);

  /**
   * Whether parts draw no electric charge.
   */
  bool infinite_electricity();

  /**
   * Whether parts draw no electric charge.
   */
  void set_infinite_electricity(bool value);

  /**
   * Whether engines and RCS thrusters draw no propellant.
   */
  bool infinite_propellant();

  /**
   * Whether engines and RCS thrusters draw no propellant.
   */
  void set_infinite_propellant(bool value);

  /**
   * Whether parts survive collisions that would otherwise destroy them.
   */
  bool no_crash_damage();

  /**
   * Whether parts survive collisions that would otherwise destroy them.
   */
  void set_no_crash_damage(bool value);

  /**
   * Whether parts may be attached in any orientation, rather than only the ones their
   * attachment nodes allow.
   */
  bool non_strict_attachment_orientation();

  /**
   * Whether parts may be attached in any orientation, rather than only the ones their
   * attachment nodes allow.
   */
  void set_non_strict_attachment_orientation(bool value);

  /**
   * Whether the game pauses whenever a vessel comes off rails.
   */
  bool pause_on_vessel_unpack();

  /**
   * Whether the game pauses whenever a vessel comes off rails.
   */
  void set_pause_on_vessel_unpack(bool value);

  /**
   * The player's reputation. Only available in career mode.
   */
  float reputation();

  /**
   * The player's reputation. Only available in career mode.
   */
  void set_reputation(float value);

  /**
   * The amount of science the player has. Only available in career and science mode.
   */
  float science();

  /**
   * The amount of science the player has. Only available in career and science mode.
   */
  void set_science(float value);

  /**
   * Whether the joints between parts are rigid and cannot break.
   */
  bool unbreakable_joints();

  /**
   * Whether the joints between parts are rigid and cannot break.
   */
  void set_unbreakable_joints(bool value);

  ::krpc::Stream<SpaceCenter::Force> add_force_stream(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::Stream<void> apply_rotation_stream(double angle, std::tuple<double, double, double> axis, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::Stream<void> fill_all_resources_stream(std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::Stream<void> fill_resources_stream(std::string resource_name, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::Stream<void> instantaneous_force_stream(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::Stream<void> max_kerbal_experience_stream();

  ::krpc::Stream<void> set_angular_velocity_stream(std::tuple<double, double, double> angular_velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::Stream<void> set_circular_orbit_stream(SpaceCenter::CelestialBody body, double altitude);

  ::krpc::Stream<void> set_direction_stream(std::tuple<double, double, double> direction, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::Stream<void> set_flight_stream(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude, double speed, double heading, double pitch, double roll, double angle_of_attack);

  ::krpc::Stream<void> set_landed_stream(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude);

  ::krpc::Stream<void> set_orbit_stream(SpaceCenter::CelestialBody body, double semi_major_axis, double eccentricity, double inclination, double longitude_of_ascending_node, double argument_of_periapsis, double mean_anomaly_at_epoch, double epoch);

  ::krpc::Stream<void> set_pitch_heading_roll_stream(double pitch, double heading, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::Stream<void> set_position_stream(std::tuple<double, double, double> position, std::optional<SpaceCenter::ReferenceFrame> reference_frame);

  ::krpc::Stream<void> set_velocity_stream(std::tuple<double, double, double> velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame);

  ::krpc::Stream<void> unlock_technology_tree_stream();

  ::krpc::Stream<void> upgrade_facilities_stream();

  ::krpc::Stream<bool> allow_part_clipping_stream();

  ::krpc::Stream<bool> biomes_visible_stream();

  ::krpc::Stream<double> funds_stream();

  ::krpc::Stream<double> gravity_multiplier_stream();

  ::krpc::Stream<bool> ignore_agency_mindset_on_contracts_stream();

  ::krpc::Stream<bool> ignore_eva_construction_mass_limit_stream();

  ::krpc::Stream<bool> ignore_kerbal_inventory_limits_stream();

  ::krpc::Stream<bool> ignore_max_temperature_stream();

  ::krpc::Stream<bool> infinite_electricity_stream();

  ::krpc::Stream<bool> infinite_propellant_stream();

  ::krpc::Stream<bool> no_crash_damage_stream();

  ::krpc::Stream<bool> non_strict_attachment_orientation_stream();

  ::krpc::Stream<bool> pause_on_vessel_unpack_stream();

  ::krpc::Stream<float> reputation_stream();

  ::krpc::Stream<float> science_stream();

  ::krpc::Stream<bool> unbreakable_joints_stream();

  ::krpc::schema::ProcedureCall add_force_call(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::schema::ProcedureCall apply_rotation_call(double angle, std::tuple<double, double, double> axis, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::schema::ProcedureCall fill_all_resources_call(std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::schema::ProcedureCall fill_resources_call(std::string resource_name, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::schema::ProcedureCall instantaneous_force_call(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame);

  ::krpc::schema::ProcedureCall max_kerbal_experience_call();

  ::krpc::schema::ProcedureCall set_angular_velocity_call(std::tuple<double, double, double> angular_velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::schema::ProcedureCall set_circular_orbit_call(SpaceCenter::CelestialBody body, double altitude);

  ::krpc::schema::ProcedureCall set_direction_call(std::tuple<double, double, double> direction, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::schema::ProcedureCall set_flight_call(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude, double speed, double heading, double pitch, double roll, double angle_of_attack);

  ::krpc::schema::ProcedureCall set_landed_call(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude);

  ::krpc::schema::ProcedureCall set_orbit_call(SpaceCenter::CelestialBody body, double semi_major_axis, double eccentricity, double inclination, double longitude_of_ascending_node, double argument_of_periapsis, double mean_anomaly_at_epoch, double epoch);

  ::krpc::schema::ProcedureCall set_pitch_heading_roll_call(double pitch, double heading, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame, std::optional<SpaceCenter::Vessel> vessel);

  ::krpc::schema::ProcedureCall set_position_call(std::tuple<double, double, double> position, std::optional<SpaceCenter::ReferenceFrame> reference_frame);

  ::krpc::schema::ProcedureCall set_velocity_call(std::tuple<double, double, double> velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame);

  ::krpc::schema::ProcedureCall unlock_technology_tree_call();

  ::krpc::schema::ProcedureCall upgrade_facilities_call();

  ::krpc::schema::ProcedureCall allow_part_clipping_call();

  ::krpc::schema::ProcedureCall set_allow_part_clipping_call(bool value);

  ::krpc::schema::ProcedureCall biomes_visible_call();

  ::krpc::schema::ProcedureCall set_biomes_visible_call(bool value);

  ::krpc::schema::ProcedureCall funds_call();

  ::krpc::schema::ProcedureCall set_funds_call(double value);

  ::krpc::schema::ProcedureCall gravity_multiplier_call();

  ::krpc::schema::ProcedureCall set_gravity_multiplier_call(double value);

  ::krpc::schema::ProcedureCall ignore_agency_mindset_on_contracts_call();

  ::krpc::schema::ProcedureCall set_ignore_agency_mindset_on_contracts_call(bool value);

  ::krpc::schema::ProcedureCall ignore_eva_construction_mass_limit_call();

  ::krpc::schema::ProcedureCall set_ignore_eva_construction_mass_limit_call(bool value);

  ::krpc::schema::ProcedureCall ignore_kerbal_inventory_limits_call();

  ::krpc::schema::ProcedureCall set_ignore_kerbal_inventory_limits_call(bool value);

  ::krpc::schema::ProcedureCall ignore_max_temperature_call();

  ::krpc::schema::ProcedureCall set_ignore_max_temperature_call(bool value);

  ::krpc::schema::ProcedureCall infinite_electricity_call();

  ::krpc::schema::ProcedureCall set_infinite_electricity_call(bool value);

  ::krpc::schema::ProcedureCall infinite_propellant_call();

  ::krpc::schema::ProcedureCall set_infinite_propellant_call(bool value);

  ::krpc::schema::ProcedureCall no_crash_damage_call();

  ::krpc::schema::ProcedureCall set_no_crash_damage_call(bool value);

  ::krpc::schema::ProcedureCall non_strict_attachment_orientation_call();

  ::krpc::schema::ProcedureCall set_non_strict_attachment_orientation_call(bool value);

  ::krpc::schema::ProcedureCall pause_on_vessel_unpack_call();

  ::krpc::schema::ProcedureCall set_pause_on_vessel_unpack_call(bool value);

  ::krpc::schema::ProcedureCall reputation_call();

  ::krpc::schema::ProcedureCall set_reputation_call(float value);

  ::krpc::schema::ProcedureCall science_call();

  ::krpc::schema::ProcedureCall set_science_call(float value);

  ::krpc::schema::ProcedureCall unbreakable_joints_call();

  ::krpc::schema::ProcedureCall set_unbreakable_joints_call(bool value);

  static ::krpc::schema::ProcedureCall add_force_call_template();

  static ::krpc::schema::ProcedureCall apply_rotation_call_template();

  static ::krpc::schema::ProcedureCall fill_all_resources_call_template();

  static ::krpc::schema::ProcedureCall fill_resources_call_template();

  static ::krpc::schema::ProcedureCall instantaneous_force_call_template();

  static ::krpc::schema::ProcedureCall max_kerbal_experience_call_template();

  static ::krpc::schema::ProcedureCall set_angular_velocity_call_template();

  static ::krpc::schema::ProcedureCall set_circular_orbit_call_template();

  static ::krpc::schema::ProcedureCall set_direction_call_template();

  static ::krpc::schema::ProcedureCall set_flight_call_template();

  static ::krpc::schema::ProcedureCall set_landed_call_template();

  static ::krpc::schema::ProcedureCall set_orbit_call_template();

  static ::krpc::schema::ProcedureCall set_pitch_heading_roll_call_template();

  static ::krpc::schema::ProcedureCall set_position_call_template();

  static ::krpc::schema::ProcedureCall set_velocity_call_template();

  static ::krpc::schema::ProcedureCall unlock_technology_tree_call_template();

  static ::krpc::schema::ProcedureCall upgrade_facilities_call_template();

  static ::krpc::schema::ProcedureCall allow_part_clipping_call_template();

  static ::krpc::schema::ProcedureCall set_allow_part_clipping_call_template();

  static ::krpc::schema::ProcedureCall biomes_visible_call_template();

  static ::krpc::schema::ProcedureCall set_biomes_visible_call_template();

  static ::krpc::schema::ProcedureCall funds_call_template();

  static ::krpc::schema::ProcedureCall set_funds_call_template();

  static ::krpc::schema::ProcedureCall gravity_multiplier_call_template();

  static ::krpc::schema::ProcedureCall set_gravity_multiplier_call_template();

  static ::krpc::schema::ProcedureCall ignore_agency_mindset_on_contracts_call_template();

  static ::krpc::schema::ProcedureCall set_ignore_agency_mindset_on_contracts_call_template();

  static ::krpc::schema::ProcedureCall ignore_eva_construction_mass_limit_call_template();

  static ::krpc::schema::ProcedureCall set_ignore_eva_construction_mass_limit_call_template();

  static ::krpc::schema::ProcedureCall ignore_kerbal_inventory_limits_call_template();

  static ::krpc::schema::ProcedureCall set_ignore_kerbal_inventory_limits_call_template();

  static ::krpc::schema::ProcedureCall ignore_max_temperature_call_template();

  static ::krpc::schema::ProcedureCall set_ignore_max_temperature_call_template();

  static ::krpc::schema::ProcedureCall infinite_electricity_call_template();

  static ::krpc::schema::ProcedureCall set_infinite_electricity_call_template();

  static ::krpc::schema::ProcedureCall infinite_propellant_call_template();

  static ::krpc::schema::ProcedureCall set_infinite_propellant_call_template();

  static ::krpc::schema::ProcedureCall no_crash_damage_call_template();

  static ::krpc::schema::ProcedureCall set_no_crash_damage_call_template();

  static ::krpc::schema::ProcedureCall non_strict_attachment_orientation_call_template();

  static ::krpc::schema::ProcedureCall set_non_strict_attachment_orientation_call_template();

  static ::krpc::schema::ProcedureCall pause_on_vessel_unpack_call_template();

  static ::krpc::schema::ProcedureCall set_pause_on_vessel_unpack_call_template();

  static ::krpc::schema::ProcedureCall reputation_call_template();

  static ::krpc::schema::ProcedureCall set_reputation_call_template();

  static ::krpc::schema::ProcedureCall science_call_template();

  static ::krpc::schema::ProcedureCall set_science_call_template();

  static ::krpc::schema::ProcedureCall unbreakable_joints_call_template();

  static ::krpc::schema::ProcedureCall set_unbreakable_joints_call_template();
};

}  // namespace services

namespace services {

inline Debug::Debug(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline SpaceCenter::Force Debug::add_force(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(part));
  _args.push_back(encoder::encode_arg(force));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  auto _data = this->_connection.invoke("Debug", "AddForce", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Force _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::apply_rotation(double angle, std::tuple<double, double, double> axis, std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(angle));
  _args.push_back(encoder::encode_arg(axis));
  _args.push_back(encoder::encode_arg(vessel));
  this->_connection.invoke("Debug", "ApplyRotation", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::fill_all_resources(std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  this->_connection.invoke("Debug", "FillAllResources", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::fill_resources(std::string resource_name, std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(resource_name));
  _args.push_back(encoder::encode_arg(vessel));
  this->_connection.invoke("Debug", "FillResources", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::instantaneous_force(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(part));
  _args.push_back(encoder::encode_arg(force));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  this->_connection.invoke("Debug", "InstantaneousForce", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::max_kerbal_experience() {
  this->_connection.invoke("Debug", "MaxKerbalExperience", {}, ::krpc::Connection::Returns::value);
}

inline void Debug::set_angular_velocity(std::tuple<double, double, double> angular_velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(angular_velocity));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  this->_connection.invoke("Debug", "SetAngularVelocity", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::set_circular_orbit(SpaceCenter::CelestialBody body, double altitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(altitude));
  this->_connection.invoke("Debug", "SetCircularOrbit", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::set_direction(std::tuple<double, double, double> direction, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  this->_connection.invoke("Debug", "SetDirection", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::set_flight(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude, double speed, double heading, double pitch = 0.0, double roll = 0.0, double angle_of_attack = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(9);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(altitude));
  _args.push_back(encoder::encode_arg(speed));
  _args.push_back(encoder::encode_arg(heading));
  _args.push_back(encoder::encode_arg(pitch));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(angle_of_attack));
  this->_connection.invoke("Debug", "SetFlight", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::set_landed(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(altitude));
  this->_connection.invoke("Debug", "SetLanded", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::set_orbit(SpaceCenter::CelestialBody body, double semi_major_axis, double eccentricity, double inclination, double longitude_of_ascending_node, double argument_of_periapsis, double mean_anomaly_at_epoch, double epoch) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(8);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(semi_major_axis));
  _args.push_back(encoder::encode_arg(eccentricity));
  _args.push_back(encoder::encode_arg(inclination));
  _args.push_back(encoder::encode_arg(longitude_of_ascending_node));
  _args.push_back(encoder::encode_arg(argument_of_periapsis));
  _args.push_back(encoder::encode_arg(mean_anomaly_at_epoch));
  _args.push_back(encoder::encode_arg(epoch));
  this->_connection.invoke("Debug", "SetOrbit", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::set_pitch_heading_roll(double pitch, double heading, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(pitch));
  _args.push_back(encoder::encode_arg(heading));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  this->_connection.invoke("Debug", "SetPitchHeadingRoll", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::set_position(std::tuple<double, double, double> position, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  this->_connection.invoke("Debug", "SetPosition", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::set_velocity(std::tuple<double, double, double> velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(velocity));
  _args.push_back(encoder::encode_arg(reference_frame));
  this->_connection.invoke("Debug", "SetVelocity", _args, ::krpc::Connection::Returns::value);
}

inline void Debug::unlock_technology_tree() {
  this->_connection.invoke("Debug", "UnlockTechnologyTree", {}, ::krpc::Connection::Returns::value);
}

inline void Debug::upgrade_facilities() {
  this->_connection.invoke("Debug", "UpgradeFacilities", {}, ::krpc::Connection::Returns::value);
}

inline bool Debug::allow_part_clipping() {
  auto _data = this->_connection.invoke("Debug", "get_AllowPartClipping", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_allow_part_clipping(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_AllowPartClipping", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::biomes_visible() {
  auto _data = this->_connection.invoke("Debug", "get_BiomesVisible", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_biomes_visible(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_BiomesVisible", _args, ::krpc::Connection::Returns::value);
}

inline double Debug::funds() {
  auto _data = this->_connection.invoke("Debug", "get_Funds", {}, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_funds(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_Funds", _args, ::krpc::Connection::Returns::value);
}

inline double Debug::gravity_multiplier() {
  auto _data = this->_connection.invoke("Debug", "get_GravityMultiplier", {}, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_gravity_multiplier(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_GravityMultiplier", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::ignore_agency_mindset_on_contracts() {
  auto _data = this->_connection.invoke("Debug", "get_IgnoreAgencyMindsetOnContracts", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_ignore_agency_mindset_on_contracts(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_IgnoreAgencyMindsetOnContracts", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::ignore_eva_construction_mass_limit() {
  auto _data = this->_connection.invoke("Debug", "get_IgnoreEVAConstructionMassLimit", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_ignore_eva_construction_mass_limit(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_IgnoreEVAConstructionMassLimit", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::ignore_kerbal_inventory_limits() {
  auto _data = this->_connection.invoke("Debug", "get_IgnoreKerbalInventoryLimits", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_ignore_kerbal_inventory_limits(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_IgnoreKerbalInventoryLimits", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::ignore_max_temperature() {
  auto _data = this->_connection.invoke("Debug", "get_IgnoreMaxTemperature", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_ignore_max_temperature(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_IgnoreMaxTemperature", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::infinite_electricity() {
  auto _data = this->_connection.invoke("Debug", "get_InfiniteElectricity", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_infinite_electricity(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_InfiniteElectricity", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::infinite_propellant() {
  auto _data = this->_connection.invoke("Debug", "get_InfinitePropellant", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_infinite_propellant(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_InfinitePropellant", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::no_crash_damage() {
  auto _data = this->_connection.invoke("Debug", "get_NoCrashDamage", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_no_crash_damage(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_NoCrashDamage", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::non_strict_attachment_orientation() {
  auto _data = this->_connection.invoke("Debug", "get_NonStrictAttachmentOrientation", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_non_strict_attachment_orientation(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_NonStrictAttachmentOrientation", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::pause_on_vessel_unpack() {
  auto _data = this->_connection.invoke("Debug", "get_PauseOnVesselUnpack", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_pause_on_vessel_unpack(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_PauseOnVesselUnpack", _args, ::krpc::Connection::Returns::value);
}

inline float Debug::reputation() {
  auto _data = this->_connection.invoke("Debug", "get_Reputation", {}, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_reputation(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_Reputation", _args, ::krpc::Connection::Returns::value);
}

inline float Debug::science() {
  auto _data = this->_connection.invoke("Debug", "get_Science", {}, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_science(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_Science", _args, ::krpc::Connection::Returns::value);
}

inline bool Debug::unbreakable_joints() {
  auto _data = this->_connection.invoke("Debug", "get_UnbreakableJoints", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void Debug::set_unbreakable_joints(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("Debug", "set_UnbreakableJoints", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<SpaceCenter::Force> Debug::add_force_stream(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(part));
  _args.push_back(encoder::encode_arg(force));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<SpaceCenter::Force>(this->_connection, this->_connection.build_call("Debug", "AddForce", _args));
}

inline ::krpc::Stream<void> Debug::apply_rotation_stream(double angle, std::tuple<double, double, double> axis, std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(angle));
  _args.push_back(encoder::encode_arg(axis));
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "ApplyRotation", _args));
}

inline ::krpc::Stream<void> Debug::fill_all_resources_stream(std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "FillAllResources", _args));
}

inline ::krpc::Stream<void> Debug::fill_resources_stream(std::string resource_name, std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(resource_name));
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "FillResources", _args));
}

inline ::krpc::Stream<void> Debug::instantaneous_force_stream(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(part));
  _args.push_back(encoder::encode_arg(force));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "InstantaneousForce", _args));
}

inline ::krpc::Stream<void> Debug::max_kerbal_experience_stream() {
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "MaxKerbalExperience"));
}

inline ::krpc::Stream<void> Debug::set_angular_velocity_stream(std::tuple<double, double, double> angular_velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(angular_velocity));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetAngularVelocity", _args));
}

inline ::krpc::Stream<void> Debug::set_circular_orbit_stream(SpaceCenter::CelestialBody body, double altitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(altitude));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetCircularOrbit", _args));
}

inline ::krpc::Stream<void> Debug::set_direction_stream(std::tuple<double, double, double> direction, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetDirection", _args));
}

inline ::krpc::Stream<void> Debug::set_flight_stream(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude, double speed, double heading, double pitch = 0.0, double roll = 0.0, double angle_of_attack = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(9);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(altitude));
  _args.push_back(encoder::encode_arg(speed));
  _args.push_back(encoder::encode_arg(heading));
  _args.push_back(encoder::encode_arg(pitch));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(angle_of_attack));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetFlight", _args));
}

inline ::krpc::Stream<void> Debug::set_landed_stream(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(altitude));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetLanded", _args));
}

inline ::krpc::Stream<void> Debug::set_orbit_stream(SpaceCenter::CelestialBody body, double semi_major_axis, double eccentricity, double inclination, double longitude_of_ascending_node, double argument_of_periapsis, double mean_anomaly_at_epoch, double epoch) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(8);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(semi_major_axis));
  _args.push_back(encoder::encode_arg(eccentricity));
  _args.push_back(encoder::encode_arg(inclination));
  _args.push_back(encoder::encode_arg(longitude_of_ascending_node));
  _args.push_back(encoder::encode_arg(argument_of_periapsis));
  _args.push_back(encoder::encode_arg(mean_anomaly_at_epoch));
  _args.push_back(encoder::encode_arg(epoch));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetOrbit", _args));
}

inline ::krpc::Stream<void> Debug::set_pitch_heading_roll_stream(double pitch, double heading, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(pitch));
  _args.push_back(encoder::encode_arg(heading));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetPitchHeadingRoll", _args));
}

inline ::krpc::Stream<void> Debug::set_position_stream(std::tuple<double, double, double> position, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetPosition", _args));
}

inline ::krpc::Stream<void> Debug::set_velocity_stream(std::tuple<double, double, double> velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(velocity));
  _args.push_back(encoder::encode_arg(reference_frame));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "SetVelocity", _args));
}

inline ::krpc::Stream<void> Debug::unlock_technology_tree_stream() {
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "UnlockTechnologyTree"));
}

inline ::krpc::Stream<void> Debug::upgrade_facilities_stream() {
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("Debug", "UpgradeFacilities"));
}

inline ::krpc::Stream<bool> Debug::allow_part_clipping_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_AllowPartClipping"));
}

inline ::krpc::Stream<bool> Debug::biomes_visible_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_BiomesVisible"));
}

inline ::krpc::Stream<double> Debug::funds_stream() {
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Debug", "get_Funds"));
}

inline ::krpc::Stream<double> Debug::gravity_multiplier_stream() {
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("Debug", "get_GravityMultiplier"));
}

inline ::krpc::Stream<bool> Debug::ignore_agency_mindset_on_contracts_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_IgnoreAgencyMindsetOnContracts"));
}

inline ::krpc::Stream<bool> Debug::ignore_eva_construction_mass_limit_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_IgnoreEVAConstructionMassLimit"));
}

inline ::krpc::Stream<bool> Debug::ignore_kerbal_inventory_limits_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_IgnoreKerbalInventoryLimits"));
}

inline ::krpc::Stream<bool> Debug::ignore_max_temperature_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_IgnoreMaxTemperature"));
}

inline ::krpc::Stream<bool> Debug::infinite_electricity_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_InfiniteElectricity"));
}

inline ::krpc::Stream<bool> Debug::infinite_propellant_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_InfinitePropellant"));
}

inline ::krpc::Stream<bool> Debug::no_crash_damage_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_NoCrashDamage"));
}

inline ::krpc::Stream<bool> Debug::non_strict_attachment_orientation_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_NonStrictAttachmentOrientation"));
}

inline ::krpc::Stream<bool> Debug::pause_on_vessel_unpack_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_PauseOnVesselUnpack"));
}

inline ::krpc::Stream<float> Debug::reputation_stream() {
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Debug", "get_Reputation"));
}

inline ::krpc::Stream<float> Debug::science_stream() {
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("Debug", "get_Science"));
}

inline ::krpc::Stream<bool> Debug::unbreakable_joints_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("Debug", "get_UnbreakableJoints"));
}

inline ::krpc::schema::ProcedureCall Debug::add_force_call(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(part));
  _args.push_back(encoder::encode_arg(force));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Debug", "AddForce", _args);
}

inline ::krpc::schema::ProcedureCall Debug::apply_rotation_call(double angle, std::tuple<double, double, double> axis, std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(angle));
  _args.push_back(encoder::encode_arg(axis));
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("Debug", "ApplyRotation", _args);
}

inline ::krpc::schema::ProcedureCall Debug::fill_all_resources_call(std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("Debug", "FillAllResources", _args);
}

inline ::krpc::schema::ProcedureCall Debug::fill_resources_call(std::string resource_name, std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(resource_name));
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("Debug", "FillResources", _args);
}

inline ::krpc::schema::ProcedureCall Debug::instantaneous_force_call(SpaceCenter::Part part, std::tuple<double, double, double> force, std::tuple<double, double, double> position, SpaceCenter::ReferenceFrame reference_frame) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(part));
  _args.push_back(encoder::encode_arg(force));
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Debug", "InstantaneousForce", _args);
}

inline ::krpc::schema::ProcedureCall Debug::max_kerbal_experience_call() {
  return this->_connection.build_call("Debug", "MaxKerbalExperience");
}

inline ::krpc::schema::ProcedureCall Debug::set_angular_velocity_call(std::tuple<double, double, double> angular_velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(angular_velocity));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("Debug", "SetAngularVelocity", _args);
}

inline ::krpc::schema::ProcedureCall Debug::set_circular_orbit_call(SpaceCenter::CelestialBody body, double altitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(altitude));
  return this->_connection.build_call("Debug", "SetCircularOrbit", _args);
}

inline ::krpc::schema::ProcedureCall Debug::set_direction_call(std::tuple<double, double, double> direction, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(direction));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("Debug", "SetDirection", _args);
}

inline ::krpc::schema::ProcedureCall Debug::set_flight_call(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude, double speed, double heading, double pitch = 0.0, double roll = 0.0, double angle_of_attack = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(9);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(altitude));
  _args.push_back(encoder::encode_arg(speed));
  _args.push_back(encoder::encode_arg(heading));
  _args.push_back(encoder::encode_arg(pitch));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(angle_of_attack));
  return this->_connection.build_call("Debug", "SetFlight", _args);
}

inline ::krpc::schema::ProcedureCall Debug::set_landed_call(SpaceCenter::CelestialBody body, double latitude, double longitude, double altitude = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(altitude));
  return this->_connection.build_call("Debug", "SetLanded", _args);
}

inline ::krpc::schema::ProcedureCall Debug::set_orbit_call(SpaceCenter::CelestialBody body, double semi_major_axis, double eccentricity, double inclination, double longitude_of_ascending_node, double argument_of_periapsis, double mean_anomaly_at_epoch, double epoch) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(8);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(semi_major_axis));
  _args.push_back(encoder::encode_arg(eccentricity));
  _args.push_back(encoder::encode_arg(inclination));
  _args.push_back(encoder::encode_arg(longitude_of_ascending_node));
  _args.push_back(encoder::encode_arg(argument_of_periapsis));
  _args.push_back(encoder::encode_arg(mean_anomaly_at_epoch));
  _args.push_back(encoder::encode_arg(epoch));
  return this->_connection.build_call("Debug", "SetOrbit", _args);
}

inline ::krpc::schema::ProcedureCall Debug::set_pitch_heading_roll_call(double pitch, double heading, double roll, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>(), std::optional<SpaceCenter::Vessel> vessel = std::optional<SpaceCenter::Vessel>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(5);
  _args.push_back(encoder::encode_arg(pitch));
  _args.push_back(encoder::encode_arg(heading));
  _args.push_back(encoder::encode_arg(roll));
  _args.push_back(encoder::encode_arg(reference_frame));
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("Debug", "SetPitchHeadingRoll", _args);
}

inline ::krpc::schema::ProcedureCall Debug::set_position_call(std::tuple<double, double, double> position, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(position));
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Debug", "SetPosition", _args);
}

inline ::krpc::schema::ProcedureCall Debug::set_velocity_call(std::tuple<double, double, double> velocity, std::optional<SpaceCenter::ReferenceFrame> reference_frame = std::optional<SpaceCenter::ReferenceFrame>()) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(velocity));
  _args.push_back(encoder::encode_arg(reference_frame));
  return this->_connection.build_call("Debug", "SetVelocity", _args);
}

inline ::krpc::schema::ProcedureCall Debug::unlock_technology_tree_call() {
  return this->_connection.build_call("Debug", "UnlockTechnologyTree");
}

inline ::krpc::schema::ProcedureCall Debug::upgrade_facilities_call() {
  return this->_connection.build_call("Debug", "UpgradeFacilities");
}

inline ::krpc::schema::ProcedureCall Debug::allow_part_clipping_call() {
  return this->_connection.build_call("Debug", "get_AllowPartClipping");
}

inline ::krpc::schema::ProcedureCall Debug::set_allow_part_clipping_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_AllowPartClipping", _args);
}

inline ::krpc::schema::ProcedureCall Debug::biomes_visible_call() {
  return this->_connection.build_call("Debug", "get_BiomesVisible");
}

inline ::krpc::schema::ProcedureCall Debug::set_biomes_visible_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_BiomesVisible", _args);
}

inline ::krpc::schema::ProcedureCall Debug::funds_call() {
  return this->_connection.build_call("Debug", "get_Funds");
}

inline ::krpc::schema::ProcedureCall Debug::set_funds_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_Funds", _args);
}

inline ::krpc::schema::ProcedureCall Debug::gravity_multiplier_call() {
  return this->_connection.build_call("Debug", "get_GravityMultiplier");
}

inline ::krpc::schema::ProcedureCall Debug::set_gravity_multiplier_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_GravityMultiplier", _args);
}

inline ::krpc::schema::ProcedureCall Debug::ignore_agency_mindset_on_contracts_call() {
  return this->_connection.build_call("Debug", "get_IgnoreAgencyMindsetOnContracts");
}

inline ::krpc::schema::ProcedureCall Debug::set_ignore_agency_mindset_on_contracts_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_IgnoreAgencyMindsetOnContracts", _args);
}

inline ::krpc::schema::ProcedureCall Debug::ignore_eva_construction_mass_limit_call() {
  return this->_connection.build_call("Debug", "get_IgnoreEVAConstructionMassLimit");
}

inline ::krpc::schema::ProcedureCall Debug::set_ignore_eva_construction_mass_limit_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_IgnoreEVAConstructionMassLimit", _args);
}

inline ::krpc::schema::ProcedureCall Debug::ignore_kerbal_inventory_limits_call() {
  return this->_connection.build_call("Debug", "get_IgnoreKerbalInventoryLimits");
}

inline ::krpc::schema::ProcedureCall Debug::set_ignore_kerbal_inventory_limits_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_IgnoreKerbalInventoryLimits", _args);
}

inline ::krpc::schema::ProcedureCall Debug::ignore_max_temperature_call() {
  return this->_connection.build_call("Debug", "get_IgnoreMaxTemperature");
}

inline ::krpc::schema::ProcedureCall Debug::set_ignore_max_temperature_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_IgnoreMaxTemperature", _args);
}

inline ::krpc::schema::ProcedureCall Debug::infinite_electricity_call() {
  return this->_connection.build_call("Debug", "get_InfiniteElectricity");
}

inline ::krpc::schema::ProcedureCall Debug::set_infinite_electricity_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_InfiniteElectricity", _args);
}

inline ::krpc::schema::ProcedureCall Debug::infinite_propellant_call() {
  return this->_connection.build_call("Debug", "get_InfinitePropellant");
}

inline ::krpc::schema::ProcedureCall Debug::set_infinite_propellant_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_InfinitePropellant", _args);
}

inline ::krpc::schema::ProcedureCall Debug::no_crash_damage_call() {
  return this->_connection.build_call("Debug", "get_NoCrashDamage");
}

inline ::krpc::schema::ProcedureCall Debug::set_no_crash_damage_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_NoCrashDamage", _args);
}

inline ::krpc::schema::ProcedureCall Debug::non_strict_attachment_orientation_call() {
  return this->_connection.build_call("Debug", "get_NonStrictAttachmentOrientation");
}

inline ::krpc::schema::ProcedureCall Debug::set_non_strict_attachment_orientation_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_NonStrictAttachmentOrientation", _args);
}

inline ::krpc::schema::ProcedureCall Debug::pause_on_vessel_unpack_call() {
  return this->_connection.build_call("Debug", "get_PauseOnVesselUnpack");
}

inline ::krpc::schema::ProcedureCall Debug::set_pause_on_vessel_unpack_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_PauseOnVesselUnpack", _args);
}

inline ::krpc::schema::ProcedureCall Debug::reputation_call() {
  return this->_connection.build_call("Debug", "get_Reputation");
}

inline ::krpc::schema::ProcedureCall Debug::set_reputation_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_Reputation", _args);
}

inline ::krpc::schema::ProcedureCall Debug::science_call() {
  return this->_connection.build_call("Debug", "get_Science");
}

inline ::krpc::schema::ProcedureCall Debug::set_science_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_Science", _args);
}

inline ::krpc::schema::ProcedureCall Debug::unbreakable_joints_call() {
  return this->_connection.build_call("Debug", "get_UnbreakableJoints");
}

inline ::krpc::schema::ProcedureCall Debug::set_unbreakable_joints_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("Debug", "set_UnbreakableJoints", _args);
}

inline ::krpc::schema::ProcedureCall Debug::add_force_call_template() {
  return ::krpc::Connection::build_call("Debug", "AddForce");
}

inline ::krpc::schema::ProcedureCall Debug::apply_rotation_call_template() {
  return ::krpc::Connection::build_call("Debug", "ApplyRotation");
}

inline ::krpc::schema::ProcedureCall Debug::fill_all_resources_call_template() {
  return ::krpc::Connection::build_call("Debug", "FillAllResources");
}

inline ::krpc::schema::ProcedureCall Debug::fill_resources_call_template() {
  return ::krpc::Connection::build_call("Debug", "FillResources");
}

inline ::krpc::schema::ProcedureCall Debug::instantaneous_force_call_template() {
  return ::krpc::Connection::build_call("Debug", "InstantaneousForce");
}

inline ::krpc::schema::ProcedureCall Debug::max_kerbal_experience_call_template() {
  return ::krpc::Connection::build_call("Debug", "MaxKerbalExperience");
}

inline ::krpc::schema::ProcedureCall Debug::set_angular_velocity_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetAngularVelocity");
}

inline ::krpc::schema::ProcedureCall Debug::set_circular_orbit_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetCircularOrbit");
}

inline ::krpc::schema::ProcedureCall Debug::set_direction_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetDirection");
}

inline ::krpc::schema::ProcedureCall Debug::set_flight_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetFlight");
}

inline ::krpc::schema::ProcedureCall Debug::set_landed_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetLanded");
}

inline ::krpc::schema::ProcedureCall Debug::set_orbit_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetOrbit");
}

inline ::krpc::schema::ProcedureCall Debug::set_pitch_heading_roll_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetPitchHeadingRoll");
}

inline ::krpc::schema::ProcedureCall Debug::set_position_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetPosition");
}

inline ::krpc::schema::ProcedureCall Debug::set_velocity_call_template() {
  return ::krpc::Connection::build_call("Debug", "SetVelocity");
}

inline ::krpc::schema::ProcedureCall Debug::unlock_technology_tree_call_template() {
  return ::krpc::Connection::build_call("Debug", "UnlockTechnologyTree");
}

inline ::krpc::schema::ProcedureCall Debug::upgrade_facilities_call_template() {
  return ::krpc::Connection::build_call("Debug", "UpgradeFacilities");
}

inline ::krpc::schema::ProcedureCall Debug::allow_part_clipping_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_AllowPartClipping");
}

inline ::krpc::schema::ProcedureCall Debug::set_allow_part_clipping_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_AllowPartClipping");
}

inline ::krpc::schema::ProcedureCall Debug::biomes_visible_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_BiomesVisible");
}

inline ::krpc::schema::ProcedureCall Debug::set_biomes_visible_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_BiomesVisible");
}

inline ::krpc::schema::ProcedureCall Debug::funds_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_Funds");
}

inline ::krpc::schema::ProcedureCall Debug::set_funds_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_Funds");
}

inline ::krpc::schema::ProcedureCall Debug::gravity_multiplier_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_GravityMultiplier");
}

inline ::krpc::schema::ProcedureCall Debug::set_gravity_multiplier_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_GravityMultiplier");
}

inline ::krpc::schema::ProcedureCall Debug::ignore_agency_mindset_on_contracts_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_IgnoreAgencyMindsetOnContracts");
}

inline ::krpc::schema::ProcedureCall Debug::set_ignore_agency_mindset_on_contracts_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_IgnoreAgencyMindsetOnContracts");
}

inline ::krpc::schema::ProcedureCall Debug::ignore_eva_construction_mass_limit_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_IgnoreEVAConstructionMassLimit");
}

inline ::krpc::schema::ProcedureCall Debug::set_ignore_eva_construction_mass_limit_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_IgnoreEVAConstructionMassLimit");
}

inline ::krpc::schema::ProcedureCall Debug::ignore_kerbal_inventory_limits_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_IgnoreKerbalInventoryLimits");
}

inline ::krpc::schema::ProcedureCall Debug::set_ignore_kerbal_inventory_limits_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_IgnoreKerbalInventoryLimits");
}

inline ::krpc::schema::ProcedureCall Debug::ignore_max_temperature_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_IgnoreMaxTemperature");
}

inline ::krpc::schema::ProcedureCall Debug::set_ignore_max_temperature_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_IgnoreMaxTemperature");
}

inline ::krpc::schema::ProcedureCall Debug::infinite_electricity_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_InfiniteElectricity");
}

inline ::krpc::schema::ProcedureCall Debug::set_infinite_electricity_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_InfiniteElectricity");
}

inline ::krpc::schema::ProcedureCall Debug::infinite_propellant_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_InfinitePropellant");
}

inline ::krpc::schema::ProcedureCall Debug::set_infinite_propellant_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_InfinitePropellant");
}

inline ::krpc::schema::ProcedureCall Debug::no_crash_damage_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_NoCrashDamage");
}

inline ::krpc::schema::ProcedureCall Debug::set_no_crash_damage_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_NoCrashDamage");
}

inline ::krpc::schema::ProcedureCall Debug::non_strict_attachment_orientation_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_NonStrictAttachmentOrientation");
}

inline ::krpc::schema::ProcedureCall Debug::set_non_strict_attachment_orientation_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_NonStrictAttachmentOrientation");
}

inline ::krpc::schema::ProcedureCall Debug::pause_on_vessel_unpack_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_PauseOnVesselUnpack");
}

inline ::krpc::schema::ProcedureCall Debug::set_pause_on_vessel_unpack_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_PauseOnVesselUnpack");
}

inline ::krpc::schema::ProcedureCall Debug::reputation_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_Reputation");
}

inline ::krpc::schema::ProcedureCall Debug::set_reputation_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_Reputation");
}

inline ::krpc::schema::ProcedureCall Debug::science_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_Science");
}

inline ::krpc::schema::ProcedureCall Debug::set_science_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_Science");
}

inline ::krpc::schema::ProcedureCall Debug::unbreakable_joints_call_template() {
  return ::krpc::Connection::build_call("Debug", "get_UnbreakableJoints");
}

inline ::krpc::schema::ProcedureCall Debug::set_unbreakable_joints_call_template() {
  return ::krpc::Connection::build_call("Debug", "set_UnbreakableJoints");
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
