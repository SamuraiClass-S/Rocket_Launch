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

class KerbalEngineerRedux : public ::krpc::RemoteService {
 public:
  explicit KerbalEngineerRedux(const ::krpc::Connection& connection);

  // Structure forward declarations
  struct BurnTime;
  struct Impact;
  struct Rendezvous;
  struct Stage;
  struct SuicideBurn;

  /**
   * The time to burn a delta-v, or `null` if the vessel has too little delta-v.
   * Throws an exception if the vessel is not the active vessel.
   * @param vessel The active vessel.
   * @param delta_v The delta-v, in m/s.
   */
  std::optional<KerbalEngineerRedux::BurnTime> burn_time(SpaceCenter::Vessel vessel, double delta_v);

  /**
   * The stages of the vessel in the editor, lowest stage number first.
   *
   * The last is the first stage to activate, and the list is empty when the editor has no
   * vessel. The thrust-to-weight ratios are for the gravity at the body's surface. The
   * masses leave out the crew.
   * @param body The body to launch from.
   * @param altitude The altitude for the atmospheric pressure, in meters.
   * @param mach The Mach number, for engines whose thrust depends on it.
   */
  std::vector<KerbalEngineerRedux::Stage> editor_stages(SpaceCenter::CelestialBody body, double altitude, double mach);

  /**
   * The impact of the vessel with the terrain, or `null` if its orbit does not meet
   * the terrain. Throws an exception if the vessel is not the active vessel.
   * @param vessel The active vessel.
   */
  std::optional<KerbalEngineerRedux::Impact> impact(SpaceCenter::Vessel vessel);

  /**
   * The transfer to the vessel's target, or `null` if it has no target, or the
   * target is the body it orbits. Throws an exception if the vessel is not the active
   * vessel.
   * @param vessel The active vessel.
   */
  std::optional<KerbalEngineerRedux::Rendezvous> rendezvous(SpaceCenter::Vessel vessel);

  /**
   * The stages of the vessel, lowest stage number first. Throws an exception if the
   * vessel is not the active vessel.
   *
   * The last is the current stage. The thrust and thrust-to-weight ratios are for the
   * pressure and gravity at the vessel's altitude.
   * @param vessel The active vessel.
   */
  std::vector<KerbalEngineerRedux::Stage> stages(SpaceCenter::Vessel vessel);

  /**
   * The suicide burn that stops the vessel at the terrain, or `null` if its orbit
   * does not meet the terrain or its thrust cannot overcome gravity. Throws an exception
   * if the vessel is not the active vessel.
   * @param vessel The active vessel.
   */
  std::optional<KerbalEngineerRedux::SuicideBurn> suicide_burn(SpaceCenter::Vessel vessel);

  /**
   * Whether Kerbal Engineer Redux is available.
   */
  bool available();

  ::krpc::Stream<std::optional<KerbalEngineerRedux::BurnTime>> burn_time_stream(SpaceCenter::Vessel vessel, double delta_v);

  ::krpc::Stream<std::vector<KerbalEngineerRedux::Stage>> editor_stages_stream(SpaceCenter::CelestialBody body, double altitude, double mach);

  ::krpc::Stream<std::optional<KerbalEngineerRedux::Impact>> impact_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<std::optional<KerbalEngineerRedux::Rendezvous>> rendezvous_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<std::vector<KerbalEngineerRedux::Stage>> stages_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<std::optional<KerbalEngineerRedux::SuicideBurn>> suicide_burn_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<bool> available_stream();

  ::krpc::schema::ProcedureCall burn_time_call(SpaceCenter::Vessel vessel, double delta_v);

  ::krpc::schema::ProcedureCall editor_stages_call(SpaceCenter::CelestialBody body, double altitude, double mach);

  ::krpc::schema::ProcedureCall impact_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall rendezvous_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall stages_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall suicide_burn_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall available_call();

  static ::krpc::schema::ProcedureCall burn_time_call_template();

  static ::krpc::schema::ProcedureCall editor_stages_call_template();

  static ::krpc::schema::ProcedureCall impact_call_template();

  static ::krpc::schema::ProcedureCall rendezvous_call_template();

  static ::krpc::schema::ProcedureCall stages_call_template();

  static ::krpc::schema::ProcedureCall suicide_burn_call_template();

  static ::krpc::schema::ProcedureCall available_call_template();

  /**
   * The time to burn a delta-v at full thrust, staging as each stage runs dry.
   */
  struct BurnTime {
    /**
     * The duration of the burn, in seconds.
     */
    double duration;
    /**
     * The time to burn half the delta-v, in seconds.
     *
     * A burn centered on a maneuver node starts this long before it.
     */
    double half_duration;

    BurnTime() : duration(), half_duration() {}

    BurnTime(double duration, double half_duration) :
duration(duration), half_duration(half_duration) {}

    bool operator==(const BurnTime& other) const {
      return this->duration == other.duration && this->half_duration == other.half_duration;
    }

    bool operator!=(const BurnTime& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const BurnTime& other) const {
      if (duration < other.duration)
        return true;
      if (other.duration < duration)
        return false;
      if (half_duration < other.half_duration)
        return true;
      return false;
    }

    bool operator>(const BurnTime& other) const {
      return other < *this;
    }

    bool operator<=(const BurnTime& other) const {
      return !(other < *this);
    }

    bool operator>=(const BurnTime& other) const {
      return !(*this < other);
    }
  };

  /**
   * The point where the vessel's orbit meets the terrain.
   */
  struct Impact {
    /**
     * The universal time of impact, in seconds.
     */
    double ut;
    /**
     * The time until impact, in seconds.
     */
    double time_to;
    /**
     * The latitude of the impact site, in degrees.
     */
    double latitude;
    /**
     * The longitude of the impact site, in degrees.
     */
    double longitude;
    /**
     * The elevation of the terrain at the impact site above sea level, in meters.
     *
     * Zero for an impact in the ocean.
     */
    double elevation;
    /**
     * The biome of the impact site.
     */
    std::string biome;

    Impact() : ut(), time_to(), latitude(), longitude(), elevation(), biome() {}

    Impact(double ut, double time_to, double latitude, double longitude, double elevation, std::string biome) :
ut(ut), time_to(time_to), latitude(latitude), longitude(longitude), elevation(elevation), biome(biome) {}

    bool operator==(const Impact& other) const {
      return this->ut == other.ut && this->time_to == other.time_to && this->latitude == other.latitude && this->longitude == other.longitude && this->elevation == other.elevation && this->biome == other.biome;
    }

    bool operator!=(const Impact& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const Impact& other) const {
      if (ut < other.ut)
        return true;
      if (other.ut < ut)
        return false;
      if (time_to < other.time_to)
        return true;
      if (other.time_to < time_to)
        return false;
      if (latitude < other.latitude)
        return true;
      if (other.latitude < latitude)
        return false;
      if (longitude < other.longitude)
        return true;
      if (other.longitude < longitude)
        return false;
      if (elevation < other.elevation)
        return true;
      if (other.elevation < elevation)
        return false;
      if (biome < other.biome)
        return true;
      return false;
    }

    bool operator>(const Impact& other) const {
      return other < *this;
    }

    bool operator<=(const Impact& other) const {
      return !(other < *this);
    }

    bool operator>=(const Impact& other) const {
      return !(*this < other);
    }
  };

  /**
   * Angles and times for a transfer to the vessel's target.
   *
   * When the vessel and target orbit different bodies, these are for the orbits of the bodies
   * that share a parent.
   */
  struct Rendezvous {
    /**
     * The angle from the vessel to the target, around the vessel's orbit, in radians.
     *
     * Negative when the target's orbit is lower.
     */
    double phase_angle;
    /**
     * The phase angle at which to start a Hohmann transfer to the target, in radians.
     */
    double intercept_angle;
    /**
     * The time until the phase angle equals the intercept angle, in seconds.
     *
     * Negative for the 20 degrees of phase after they pass.
     */
    double time_to_intercept_angle;
    /**
     * The angle to the ascending node with the target's orbit, in radians.
     *
     * When the vessel or target is landed, the rotation until the launch site passes under
     * the ascending node.
     */
    double angle_to_ascending_node;
    /**
     * The angle to the descending node with the target's orbit, in radians.
     *
     * When the vessel or target is landed, the rotation until the launch site passes under
     * the descending node.
     */
    double angle_to_descending_node;
    /**
     * The time until the ascending node with the target's orbit, in seconds.
     */
    double time_to_ascending_node;
    /**
     * The time until the descending node with the target's orbit, in seconds.
     */
    double time_to_descending_node;

    Rendezvous() : phase_angle(), intercept_angle(), time_to_intercept_angle(), angle_to_ascending_node(), angle_to_descending_node(), time_to_ascending_node(), time_to_descending_node() {}

    Rendezvous(double phase_angle, double intercept_angle, double time_to_intercept_angle, double angle_to_ascending_node, double angle_to_descending_node, double time_to_ascending_node, double time_to_descending_node) :
phase_angle(phase_angle), intercept_angle(intercept_angle), time_to_intercept_angle(time_to_intercept_angle), angle_to_ascending_node(angle_to_ascending_node), angle_to_descending_node(angle_to_descending_node), time_to_ascending_node(time_to_ascending_node), time_to_descending_node(time_to_descending_node) {}

    bool operator==(const Rendezvous& other) const {
      return this->phase_angle == other.phase_angle && this->intercept_angle == other.intercept_angle && this->time_to_intercept_angle == other.time_to_intercept_angle && this->angle_to_ascending_node == other.angle_to_ascending_node && this->angle_to_descending_node == other.angle_to_descending_node && this->time_to_ascending_node == other.time_to_ascending_node && this->time_to_descending_node == other.time_to_descending_node;
    }

    bool operator!=(const Rendezvous& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const Rendezvous& other) const {
      if (phase_angle < other.phase_angle)
        return true;
      if (other.phase_angle < phase_angle)
        return false;
      if (intercept_angle < other.intercept_angle)
        return true;
      if (other.intercept_angle < intercept_angle)
        return false;
      if (time_to_intercept_angle < other.time_to_intercept_angle)
        return true;
      if (other.time_to_intercept_angle < time_to_intercept_angle)
        return false;
      if (angle_to_ascending_node < other.angle_to_ascending_node)
        return true;
      if (other.angle_to_ascending_node < angle_to_ascending_node)
        return false;
      if (angle_to_descending_node < other.angle_to_descending_node)
        return true;
      if (other.angle_to_descending_node < angle_to_descending_node)
        return false;
      if (time_to_ascending_node < other.time_to_ascending_node)
        return true;
      if (other.time_to_ascending_node < time_to_ascending_node)
        return false;
      if (time_to_descending_node < other.time_to_descending_node)
        return true;
      return false;
    }

    bool operator>(const Rendezvous& other) const {
      return other < *this;
    }

    bool operator<=(const Rendezvous& other) const {
      return !(other < *this);
    }

    bool operator>=(const Rendezvous& other) const {
      return !(*this < other);
    }
  };

  /**
   * A stage of the vessel, from the simulation of Kerbal Engineer Redux.
   */
  struct Stage {
    /**
     * The stage number.
     */
    int32_t number;
    /**
     * The delta-v of the stage, in m/s.
     */
    double delta_v;
    /**
     * The delta-v of the stage and the stages after it, in m/s.
     */
    double total_delta_v;
    /**
     * The specific impulse of the stage, in seconds.
     */
    double specific_impulse;
    /**
     * The thrust of the stage at the current throttle, in Newtons.
     */
    double thrust;
    /**
     * The thrust of the stage at full throttle, in Newtons.
     */
    double available_thrust;
    /**
     * The thrust-to-weight ratio at the start of the stage, at the current throttle.
     */
    double twr;
    /**
     * The thrust-to-weight ratio at the start of the stage, at full throttle.
     */
    double available_twr;
    /**
     * The highest thrust-to-weight ratio during the stage, at full throttle.
     */
    double max_twr;
    /**
     * The mass of the vessel at the start of the stage, in kilograms.
     */
    double start_mass;
    /**
     * The mass the vessel loses over the stage, in kilograms.
     *
     * The resources the stage burns and the parts it drops.
     */
    double mass_lost;
    /**
     * The mass of the resources the stage burns, in kilograms.
     */
    double resource_mass;
    /**
     * The burn time of the stage at full throttle, in seconds.
     */
    double burn_time;
    /**
     * The burn time of the stage and the stages after it, in seconds.
     */
    double total_burn_time;
    /**
     * The torque from the thrust at full throttle about the center of mass at the start
     * of the stage, in N·m.
     */
    double available_thrust_torque;
    /**
     * The angle between the thrust and the direction to the center of mass, in degrees.
     */
    double thrust_offset_angle;
    /**
     * The specific impulse of the RCS thrusters, in seconds.
     */
    double rcs_specific_impulse;
    /**
     * The thrust of the RCS thrusters, in Newtons.
     */
    double rcs_thrust;
    /**
     * The RCS delta-v at the start of the stage, in m/s.
     */
    double rcs_start_delta_v;
    /**
     * The RCS delta-v at the end of the stage, in m/s.
     */
    double rcs_end_delta_v;
    /**
     * The RCS thrust-to-weight ratio at the start of the stage.
     */
    double rcs_start_twr;
    /**
     * The RCS thrust-to-weight ratio at the end of the stage.
     */
    double rcs_end_twr;
    /**
     * The burn time of the RCS thrusters, in seconds.
     */
    double rcs_burn_time;
    /**
     * The cost of the vessel at the start of the stage.
     */
    double start_cost;
    /**
     * The cost the vessel loses over the stage.
     *
     * The resources the stage burns and the parts it drops.
     */
    double cost_lost;
    /**
     * The number of parts at the start of the stage.
     */
    int32_t start_part_count;
    /**
     * The number of parts the stage drops.
     */
    int32_t dropped_part_count;

    Stage() : number(), delta_v(), total_delta_v(), specific_impulse(), thrust(), available_thrust(), twr(), available_twr(), max_twr(), start_mass(), mass_lost(), resource_mass(), burn_time(), total_burn_time(), available_thrust_torque(), thrust_offset_angle(), rcs_specific_impulse(), rcs_thrust(), rcs_start_delta_v(), rcs_end_delta_v(), rcs_start_twr(), rcs_end_twr(), rcs_burn_time(), start_cost(), cost_lost(), start_part_count(), dropped_part_count() {}

    Stage(int32_t number, double delta_v, double total_delta_v, double specific_impulse, double thrust, double available_thrust, double twr, double available_twr, double max_twr, double start_mass, double mass_lost, double resource_mass, double burn_time, double total_burn_time, double available_thrust_torque, double thrust_offset_angle, double rcs_specific_impulse, double rcs_thrust, double rcs_start_delta_v, double rcs_end_delta_v, double rcs_start_twr, double rcs_end_twr, double rcs_burn_time, double start_cost, double cost_lost, int32_t start_part_count, int32_t dropped_part_count) :
number(number), delta_v(delta_v), total_delta_v(total_delta_v), specific_impulse(specific_impulse), thrust(thrust), available_thrust(available_thrust), twr(twr), available_twr(available_twr), max_twr(max_twr), start_mass(start_mass), mass_lost(mass_lost), resource_mass(resource_mass), burn_time(burn_time), total_burn_time(total_burn_time), available_thrust_torque(available_thrust_torque), thrust_offset_angle(thrust_offset_angle), rcs_specific_impulse(rcs_specific_impulse), rcs_thrust(rcs_thrust), rcs_start_delta_v(rcs_start_delta_v), rcs_end_delta_v(rcs_end_delta_v), rcs_start_twr(rcs_start_twr), rcs_end_twr(rcs_end_twr), rcs_burn_time(rcs_burn_time), start_cost(start_cost), cost_lost(cost_lost), start_part_count(start_part_count), dropped_part_count(dropped_part_count) {}

    bool operator==(const Stage& other) const {
      return this->number == other.number && this->delta_v == other.delta_v && this->total_delta_v == other.total_delta_v && this->specific_impulse == other.specific_impulse && this->thrust == other.thrust && this->available_thrust == other.available_thrust && this->twr == other.twr && this->available_twr == other.available_twr && this->max_twr == other.max_twr && this->start_mass == other.start_mass && this->mass_lost == other.mass_lost && this->resource_mass == other.resource_mass && this->burn_time == other.burn_time && this->total_burn_time == other.total_burn_time && this->available_thrust_torque == other.available_thrust_torque && this->thrust_offset_angle == other.thrust_offset_angle && this->rcs_specific_impulse == other.rcs_specific_impulse && this->rcs_thrust == other.rcs_thrust && this->rcs_start_delta_v == other.rcs_start_delta_v && this->rcs_end_delta_v == other.rcs_end_delta_v && this->rcs_start_twr == other.rcs_start_twr && this->rcs_end_twr == other.rcs_end_twr && this->rcs_burn_time == other.rcs_burn_time && this->start_cost == other.start_cost && this->cost_lost == other.cost_lost && this->start_part_count == other.start_part_count && this->dropped_part_count == other.dropped_part_count;
    }

    bool operator!=(const Stage& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const Stage& other) const {
      if (number < other.number)
        return true;
      if (other.number < number)
        return false;
      if (delta_v < other.delta_v)
        return true;
      if (other.delta_v < delta_v)
        return false;
      if (total_delta_v < other.total_delta_v)
        return true;
      if (other.total_delta_v < total_delta_v)
        return false;
      if (specific_impulse < other.specific_impulse)
        return true;
      if (other.specific_impulse < specific_impulse)
        return false;
      if (thrust < other.thrust)
        return true;
      if (other.thrust < thrust)
        return false;
      if (available_thrust < other.available_thrust)
        return true;
      if (other.available_thrust < available_thrust)
        return false;
      if (twr < other.twr)
        return true;
      if (other.twr < twr)
        return false;
      if (available_twr < other.available_twr)
        return true;
      if (other.available_twr < available_twr)
        return false;
      if (max_twr < other.max_twr)
        return true;
      if (other.max_twr < max_twr)
        return false;
      if (start_mass < other.start_mass)
        return true;
      if (other.start_mass < start_mass)
        return false;
      if (mass_lost < other.mass_lost)
        return true;
      if (other.mass_lost < mass_lost)
        return false;
      if (resource_mass < other.resource_mass)
        return true;
      if (other.resource_mass < resource_mass)
        return false;
      if (burn_time < other.burn_time)
        return true;
      if (other.burn_time < burn_time)
        return false;
      if (total_burn_time < other.total_burn_time)
        return true;
      if (other.total_burn_time < total_burn_time)
        return false;
      if (available_thrust_torque < other.available_thrust_torque)
        return true;
      if (other.available_thrust_torque < available_thrust_torque)
        return false;
      if (thrust_offset_angle < other.thrust_offset_angle)
        return true;
      if (other.thrust_offset_angle < thrust_offset_angle)
        return false;
      if (rcs_specific_impulse < other.rcs_specific_impulse)
        return true;
      if (other.rcs_specific_impulse < rcs_specific_impulse)
        return false;
      if (rcs_thrust < other.rcs_thrust)
        return true;
      if (other.rcs_thrust < rcs_thrust)
        return false;
      if (rcs_start_delta_v < other.rcs_start_delta_v)
        return true;
      if (other.rcs_start_delta_v < rcs_start_delta_v)
        return false;
      if (rcs_end_delta_v < other.rcs_end_delta_v)
        return true;
      if (other.rcs_end_delta_v < rcs_end_delta_v)
        return false;
      if (rcs_start_twr < other.rcs_start_twr)
        return true;
      if (other.rcs_start_twr < rcs_start_twr)
        return false;
      if (rcs_end_twr < other.rcs_end_twr)
        return true;
      if (other.rcs_end_twr < rcs_end_twr)
        return false;
      if (rcs_burn_time < other.rcs_burn_time)
        return true;
      if (other.rcs_burn_time < rcs_burn_time)
        return false;
      if (start_cost < other.start_cost)
        return true;
      if (other.start_cost < start_cost)
        return false;
      if (cost_lost < other.cost_lost)
        return true;
      if (other.cost_lost < cost_lost)
        return false;
      if (start_part_count < other.start_part_count)
        return true;
      if (other.start_part_count < start_part_count)
        return false;
      if (dropped_part_count < other.dropped_part_count)
        return true;
      return false;
    }

    bool operator>(const Stage& other) const {
      return other < *this;
    }

    bool operator<=(const Stage& other) const {
      return !(other < *this);
    }

    bool operator>=(const Stage& other) const {
      return !(*this < other);
    }
  };

  /**
   * The latest burn at full thrust, against the surface velocity, that stops the vessel at
   * the terrain.
   */
  struct SuicideBurn {
    /**
     * The universal time at which the burn starts, in seconds.
     */
    double ut;
    /**
     * The time until the burn starts, in seconds.
     */
    double time_to;
    /**
     * The altitude above sea level at which the burn starts, in meters.
     */
    double altitude;
    /**
     * The delta-v of the burn, in m/s.
     */
    double delta_v;
    /**
     * The distance along the orbit to the start of the burn, in meters.
     */
    double distance;
    /**
     * The duration of the burn, in seconds.
     */
    double duration;

    SuicideBurn() : ut(), time_to(), altitude(), delta_v(), distance(), duration() {}

    SuicideBurn(double ut, double time_to, double altitude, double delta_v, double distance, double duration) :
ut(ut), time_to(time_to), altitude(altitude), delta_v(delta_v), distance(distance), duration(duration) {}

    bool operator==(const SuicideBurn& other) const {
      return this->ut == other.ut && this->time_to == other.time_to && this->altitude == other.altitude && this->delta_v == other.delta_v && this->distance == other.distance && this->duration == other.duration;
    }

    bool operator!=(const SuicideBurn& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const SuicideBurn& other) const {
      if (ut < other.ut)
        return true;
      if (other.ut < ut)
        return false;
      if (time_to < other.time_to)
        return true;
      if (other.time_to < time_to)
        return false;
      if (altitude < other.altitude)
        return true;
      if (other.altitude < altitude)
        return false;
      if (delta_v < other.delta_v)
        return true;
      if (other.delta_v < delta_v)
        return false;
      if (distance < other.distance)
        return true;
      if (other.distance < distance)
        return false;
      if (duration < other.duration)
        return true;
      return false;
    }

    bool operator>(const SuicideBurn& other) const {
      return other < *this;
    }

    bool operator<=(const SuicideBurn& other) const {
      return !(other < *this);
    }

    bool operator>=(const SuicideBurn& other) const {
      return !(*this < other);
    }
  };
};

}  // namespace services

namespace encoder {

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::KerbalEngineerRedux::BurnTime& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.duration));
    structMessage.add_items(encode_item(value.half_duration));
    return krpc::encoder::encode(structMessage);
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::KerbalEngineerRedux::Impact& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.ut));
    structMessage.add_items(encode_item(value.time_to));
    structMessage.add_items(encode_item(value.latitude));
    structMessage.add_items(encode_item(value.longitude));
    structMessage.add_items(encode_item(value.elevation));
    structMessage.add_items(encode_item(value.biome));
    return krpc::encoder::encode(structMessage);
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::KerbalEngineerRedux::Rendezvous& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.phase_angle));
    structMessage.add_items(encode_item(value.intercept_angle));
    structMessage.add_items(encode_item(value.time_to_intercept_angle));
    structMessage.add_items(encode_item(value.angle_to_ascending_node));
    structMessage.add_items(encode_item(value.angle_to_descending_node));
    structMessage.add_items(encode_item(value.time_to_ascending_node));
    structMessage.add_items(encode_item(value.time_to_descending_node));
    return krpc::encoder::encode(structMessage);
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::KerbalEngineerRedux::Stage& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.number));
    structMessage.add_items(encode_item(value.delta_v));
    structMessage.add_items(encode_item(value.total_delta_v));
    structMessage.add_items(encode_item(value.specific_impulse));
    structMessage.add_items(encode_item(value.thrust));
    structMessage.add_items(encode_item(value.available_thrust));
    structMessage.add_items(encode_item(value.twr));
    structMessage.add_items(encode_item(value.available_twr));
    structMessage.add_items(encode_item(value.max_twr));
    structMessage.add_items(encode_item(value.start_mass));
    structMessage.add_items(encode_item(value.mass_lost));
    structMessage.add_items(encode_item(value.resource_mass));
    structMessage.add_items(encode_item(value.burn_time));
    structMessage.add_items(encode_item(value.total_burn_time));
    structMessage.add_items(encode_item(value.available_thrust_torque));
    structMessage.add_items(encode_item(value.thrust_offset_angle));
    structMessage.add_items(encode_item(value.rcs_specific_impulse));
    structMessage.add_items(encode_item(value.rcs_thrust));
    structMessage.add_items(encode_item(value.rcs_start_delta_v));
    structMessage.add_items(encode_item(value.rcs_end_delta_v));
    structMessage.add_items(encode_item(value.rcs_start_twr));
    structMessage.add_items(encode_item(value.rcs_end_twr));
    structMessage.add_items(encode_item(value.rcs_burn_time));
    structMessage.add_items(encode_item(value.start_cost));
    structMessage.add_items(encode_item(value.cost_lost));
    structMessage.add_items(encode_item(value.start_part_count));
    structMessage.add_items(encode_item(value.dropped_part_count));
    return krpc::encoder::encode(structMessage);
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::KerbalEngineerRedux::SuicideBurn& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.ut));
    structMessage.add_items(encode_item(value.time_to));
    structMessage.add_items(encode_item(value.altitude));
    structMessage.add_items(encode_item(value.delta_v));
    structMessage.add_items(encode_item(value.distance));
    structMessage.add_items(encode_item(value.duration));
    return krpc::encoder::encode(structMessage);
  }

}  // namespace encoder

namespace decoder {

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::KerbalEngineerRedux::BurnTime& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 2)
      throw EncodingError("Value for BurnTime does not have all of its fields");
    decode_item(value.duration, structMessage.items(0), connection);
    decode_item(value.half_duration, structMessage.items(1), connection);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::KerbalEngineerRedux::Impact& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 6)
      throw EncodingError("Value for Impact does not have all of its fields");
    decode_item(value.ut, structMessage.items(0), connection);
    decode_item(value.time_to, structMessage.items(1), connection);
    decode_item(value.latitude, structMessage.items(2), connection);
    decode_item(value.longitude, structMessage.items(3), connection);
    decode_item(value.elevation, structMessage.items(4), connection);
    decode_item(value.biome, structMessage.items(5), connection);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::KerbalEngineerRedux::Rendezvous& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 7)
      throw EncodingError("Value for Rendezvous does not have all of its fields");
    decode_item(value.phase_angle, structMessage.items(0), connection);
    decode_item(value.intercept_angle, structMessage.items(1), connection);
    decode_item(value.time_to_intercept_angle, structMessage.items(2), connection);
    decode_item(value.angle_to_ascending_node, structMessage.items(3), connection);
    decode_item(value.angle_to_descending_node, structMessage.items(4), connection);
    decode_item(value.time_to_ascending_node, structMessage.items(5), connection);
    decode_item(value.time_to_descending_node, structMessage.items(6), connection);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::KerbalEngineerRedux::Stage& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 27)
      throw EncodingError("Value for Stage does not have all of its fields");
    decode_item(value.number, structMessage.items(0), connection);
    decode_item(value.delta_v, structMessage.items(1), connection);
    decode_item(value.total_delta_v, structMessage.items(2), connection);
    decode_item(value.specific_impulse, structMessage.items(3), connection);
    decode_item(value.thrust, structMessage.items(4), connection);
    decode_item(value.available_thrust, structMessage.items(5), connection);
    decode_item(value.twr, structMessage.items(6), connection);
    decode_item(value.available_twr, structMessage.items(7), connection);
    decode_item(value.max_twr, structMessage.items(8), connection);
    decode_item(value.start_mass, structMessage.items(9), connection);
    decode_item(value.mass_lost, structMessage.items(10), connection);
    decode_item(value.resource_mass, structMessage.items(11), connection);
    decode_item(value.burn_time, structMessage.items(12), connection);
    decode_item(value.total_burn_time, structMessage.items(13), connection);
    decode_item(value.available_thrust_torque, structMessage.items(14), connection);
    decode_item(value.thrust_offset_angle, structMessage.items(15), connection);
    decode_item(value.rcs_specific_impulse, structMessage.items(16), connection);
    decode_item(value.rcs_thrust, structMessage.items(17), connection);
    decode_item(value.rcs_start_delta_v, structMessage.items(18), connection);
    decode_item(value.rcs_end_delta_v, structMessage.items(19), connection);
    decode_item(value.rcs_start_twr, structMessage.items(20), connection);
    decode_item(value.rcs_end_twr, structMessage.items(21), connection);
    decode_item(value.rcs_burn_time, structMessage.items(22), connection);
    decode_item(value.start_cost, structMessage.items(23), connection);
    decode_item(value.cost_lost, structMessage.items(24), connection);
    decode_item(value.start_part_count, structMessage.items(25), connection);
    decode_item(value.dropped_part_count, structMessage.items(26), connection);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::KerbalEngineerRedux::SuicideBurn& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 6)
      throw EncodingError("Value for SuicideBurn does not have all of its fields");
    decode_item(value.ut, structMessage.items(0), connection);
    decode_item(value.time_to, structMessage.items(1), connection);
    decode_item(value.altitude, structMessage.items(2), connection);
    decode_item(value.delta_v, structMessage.items(3), connection);
    decode_item(value.distance, structMessage.items(4), connection);
    decode_item(value.duration, structMessage.items(5), connection);
  }

}  // namespace decoder

inline std::size_t hash_value(const services::KerbalEngineerRedux::BurnTime& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.duration));
  hash_combine(&seed, hash_value(value.half_duration));
  return seed;
}

inline std::size_t hash_value(const services::KerbalEngineerRedux::Impact& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.ut));
  hash_combine(&seed, hash_value(value.time_to));
  hash_combine(&seed, hash_value(value.latitude));
  hash_combine(&seed, hash_value(value.longitude));
  hash_combine(&seed, hash_value(value.elevation));
  hash_combine(&seed, hash_value(value.biome));
  return seed;
}

inline std::size_t hash_value(const services::KerbalEngineerRedux::Rendezvous& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.phase_angle));
  hash_combine(&seed, hash_value(value.intercept_angle));
  hash_combine(&seed, hash_value(value.time_to_intercept_angle));
  hash_combine(&seed, hash_value(value.angle_to_ascending_node));
  hash_combine(&seed, hash_value(value.angle_to_descending_node));
  hash_combine(&seed, hash_value(value.time_to_ascending_node));
  hash_combine(&seed, hash_value(value.time_to_descending_node));
  return seed;
}

inline std::size_t hash_value(const services::KerbalEngineerRedux::Stage& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.number));
  hash_combine(&seed, hash_value(value.delta_v));
  hash_combine(&seed, hash_value(value.total_delta_v));
  hash_combine(&seed, hash_value(value.specific_impulse));
  hash_combine(&seed, hash_value(value.thrust));
  hash_combine(&seed, hash_value(value.available_thrust));
  hash_combine(&seed, hash_value(value.twr));
  hash_combine(&seed, hash_value(value.available_twr));
  hash_combine(&seed, hash_value(value.max_twr));
  hash_combine(&seed, hash_value(value.start_mass));
  hash_combine(&seed, hash_value(value.mass_lost));
  hash_combine(&seed, hash_value(value.resource_mass));
  hash_combine(&seed, hash_value(value.burn_time));
  hash_combine(&seed, hash_value(value.total_burn_time));
  hash_combine(&seed, hash_value(value.available_thrust_torque));
  hash_combine(&seed, hash_value(value.thrust_offset_angle));
  hash_combine(&seed, hash_value(value.rcs_specific_impulse));
  hash_combine(&seed, hash_value(value.rcs_thrust));
  hash_combine(&seed, hash_value(value.rcs_start_delta_v));
  hash_combine(&seed, hash_value(value.rcs_end_delta_v));
  hash_combine(&seed, hash_value(value.rcs_start_twr));
  hash_combine(&seed, hash_value(value.rcs_end_twr));
  hash_combine(&seed, hash_value(value.rcs_burn_time));
  hash_combine(&seed, hash_value(value.start_cost));
  hash_combine(&seed, hash_value(value.cost_lost));
  hash_combine(&seed, hash_value(value.start_part_count));
  hash_combine(&seed, hash_value(value.dropped_part_count));
  return seed;
}

inline std::size_t hash_value(const services::KerbalEngineerRedux::SuicideBurn& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.ut));
  hash_combine(&seed, hash_value(value.time_to));
  hash_combine(&seed, hash_value(value.altitude));
  hash_combine(&seed, hash_value(value.delta_v));
  hash_combine(&seed, hash_value(value.distance));
  hash_combine(&seed, hash_value(value.duration));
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

inline KerbalEngineerRedux::KerbalEngineerRedux(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline std::optional<KerbalEngineerRedux::BurnTime> KerbalEngineerRedux::burn_time(SpaceCenter::Vessel vessel, double delta_v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(delta_v));
  auto _data = this->_connection.invoke("KerbalEngineerRedux", "BurnTime", _args, ::krpc::Connection::Returns::value);
  std::optional<KerbalEngineerRedux::BurnTime> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<KerbalEngineerRedux::Stage> KerbalEngineerRedux::editor_stages(SpaceCenter::CelestialBody body, double altitude = 0.0, double mach = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(altitude));
  _args.push_back(encoder::encode_arg(mach));
  auto _data = this->_connection.invoke("KerbalEngineerRedux", "EditorStages", _args, ::krpc::Connection::Returns::value);
  std::vector<KerbalEngineerRedux::Stage> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<KerbalEngineerRedux::Impact> KerbalEngineerRedux::impact(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("KerbalEngineerRedux", "Impact", _args, ::krpc::Connection::Returns::value);
  std::optional<KerbalEngineerRedux::Impact> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<KerbalEngineerRedux::Rendezvous> KerbalEngineerRedux::rendezvous(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("KerbalEngineerRedux", "Rendezvous", _args, ::krpc::Connection::Returns::value);
  std::optional<KerbalEngineerRedux::Rendezvous> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<KerbalEngineerRedux::Stage> KerbalEngineerRedux::stages(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("KerbalEngineerRedux", "Stages", _args, ::krpc::Connection::Returns::value);
  std::vector<KerbalEngineerRedux::Stage> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<KerbalEngineerRedux::SuicideBurn> KerbalEngineerRedux::suicide_burn(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("KerbalEngineerRedux", "SuicideBurn", _args, ::krpc::Connection::Returns::value);
  std::optional<KerbalEngineerRedux::SuicideBurn> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool KerbalEngineerRedux::available() {
  auto _data = this->_connection.invoke("KerbalEngineerRedux", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::optional<KerbalEngineerRedux::BurnTime>> KerbalEngineerRedux::burn_time_stream(SpaceCenter::Vessel vessel, double delta_v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(delta_v));
  return ::krpc::Stream<std::optional<KerbalEngineerRedux::BurnTime>>(this->_connection, this->_connection.build_call("KerbalEngineerRedux", "BurnTime", _args));
}

inline ::krpc::Stream<std::vector<KerbalEngineerRedux::Stage>> KerbalEngineerRedux::editor_stages_stream(SpaceCenter::CelestialBody body, double altitude = 0.0, double mach = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(altitude));
  _args.push_back(encoder::encode_arg(mach));
  return ::krpc::Stream<std::vector<KerbalEngineerRedux::Stage>>(this->_connection, this->_connection.build_call("KerbalEngineerRedux", "EditorStages", _args));
}

inline ::krpc::Stream<std::optional<KerbalEngineerRedux::Impact>> KerbalEngineerRedux::impact_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<std::optional<KerbalEngineerRedux::Impact>>(this->_connection, this->_connection.build_call("KerbalEngineerRedux", "Impact", _args));
}

inline ::krpc::Stream<std::optional<KerbalEngineerRedux::Rendezvous>> KerbalEngineerRedux::rendezvous_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<std::optional<KerbalEngineerRedux::Rendezvous>>(this->_connection, this->_connection.build_call("KerbalEngineerRedux", "Rendezvous", _args));
}

inline ::krpc::Stream<std::vector<KerbalEngineerRedux::Stage>> KerbalEngineerRedux::stages_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<std::vector<KerbalEngineerRedux::Stage>>(this->_connection, this->_connection.build_call("KerbalEngineerRedux", "Stages", _args));
}

inline ::krpc::Stream<std::optional<KerbalEngineerRedux::SuicideBurn>> KerbalEngineerRedux::suicide_burn_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<std::optional<KerbalEngineerRedux::SuicideBurn>>(this->_connection, this->_connection.build_call("KerbalEngineerRedux", "SuicideBurn", _args));
}

inline ::krpc::Stream<bool> KerbalEngineerRedux::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("KerbalEngineerRedux", "get_Available"));
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::burn_time_call(SpaceCenter::Vessel vessel, double delta_v) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(vessel));
  _args.push_back(encoder::encode_arg(delta_v));
  return this->_connection.build_call("KerbalEngineerRedux", "BurnTime", _args);
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::editor_stages_call(SpaceCenter::CelestialBody body, double altitude = 0.0, double mach = 0.0) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(altitude));
  _args.push_back(encoder::encode_arg(mach));
  return this->_connection.build_call("KerbalEngineerRedux", "EditorStages", _args);
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::impact_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("KerbalEngineerRedux", "Impact", _args);
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::rendezvous_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("KerbalEngineerRedux", "Rendezvous", _args);
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::stages_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("KerbalEngineerRedux", "Stages", _args);
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::suicide_burn_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("KerbalEngineerRedux", "SuicideBurn", _args);
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::available_call() {
  return this->_connection.build_call("KerbalEngineerRedux", "get_Available");
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::burn_time_call_template() {
  return ::krpc::Connection::build_call("KerbalEngineerRedux", "BurnTime");
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::editor_stages_call_template() {
  return ::krpc::Connection::build_call("KerbalEngineerRedux", "EditorStages");
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::impact_call_template() {
  return ::krpc::Connection::build_call("KerbalEngineerRedux", "Impact");
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::rendezvous_call_template() {
  return ::krpc::Connection::build_call("KerbalEngineerRedux", "Rendezvous");
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::stages_call_template() {
  return ::krpc::Connection::build_call("KerbalEngineerRedux", "Stages");
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::suicide_burn_call_template() {
  return ::krpc::Connection::build_call("KerbalEngineerRedux", "SuicideBurn");
}

inline ::krpc::schema::ProcedureCall KerbalEngineerRedux::available_call_template() {
  return ::krpc::Connection::build_call("KerbalEngineerRedux", "get_Available");
}
}  // namespace services

}  // namespace krpc

// A structure is a type of this program's own, so unlike a tuple it can be given a std::hash,
// and an unordered container of one needs nothing further.
namespace std {

template <>
struct hash<krpc::services::KerbalEngineerRedux::BurnTime> {
  std::size_t operator()(const krpc::services::KerbalEngineerRedux::BurnTime& value) const {
    return krpc::hash_value(value);
  }
};

template <>
struct hash<krpc::services::KerbalEngineerRedux::Impact> {
  std::size_t operator()(const krpc::services::KerbalEngineerRedux::Impact& value) const {
    return krpc::hash_value(value);
  }
};

template <>
struct hash<krpc::services::KerbalEngineerRedux::Rendezvous> {
  std::size_t operator()(const krpc::services::KerbalEngineerRedux::Rendezvous& value) const {
    return krpc::hash_value(value);
  }
};

template <>
struct hash<krpc::services::KerbalEngineerRedux::Stage> {
  std::size_t operator()(const krpc::services::KerbalEngineerRedux::Stage& value) const {
    return krpc::hash_value(value);
  }
};

template <>
struct hash<krpc::services::KerbalEngineerRedux::SuicideBurn> {
  std::size_t operator()(const krpc::services::KerbalEngineerRedux::SuicideBurn& value) const {
    return krpc::hash_value(value);
  }
};

}  // namespace std

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
