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

class MechJeb : public ::krpc::RemoteService {
 public:
  explicit MechJeb(const ::krpc::Connection& connection);

  // Class forward declarations
  class AircraftApproach;
  class AircraftAutopilot;
  class AscentGuidance;
  class AscentSettings;
  class AttitudeAdjustment;
  class Autostaging;
  class ClassicPath;
  class DeployableController;
  class DockingAutopilot;
  class LandingGuidance;
  class ManeuverPlanner;
  class OperationAdvancedTransfer;
  class OperationApoapsis;
  class OperationCircularize;
  class OperationCourseCorrection;
  class OperationEccentricity;
  class OperationEllipticize;
  class OperationInclination;
  class OperationInterplanetaryTransfer;
  class OperationKillRelVel;
  class OperationLambert;
  class OperationLan;
  class OperationLongitude;
  class OperationMoonReturn;
  class OperationPeriapsis;
  class OperationPlane;
  class OperationResonantOrbit;
  class OperationSemiMajor;
  class OperationTransfer;
  class PVGSettings;
  class RendezvousAutopilot;
  class RoverAutopilot;
  class RoverWaypoint;
  class SmartASS;
  class SmartRCS;
  class TargetController;
  class ThrustLimiter;
  class TimeSelector;
  class Translatron;
  class Utilities;

  /**
   * A general error in the service.
   */
  class MJServiceException : public ::krpc::ServerError {
   public:
    inline explicit MJServiceException(const std::string& msg) : ::krpc::ServerError(msg) {}
  };

  /**
   * Thrown when an operation cannot make its nodes, such as when it needs a target and
   * there is none.
   */
  class OperationException : public ::krpc::ServerError {
   public:
    inline explicit OperationException(const std::string& msg) : ::krpc::ServerError(msg) {}
  };

  /**
   * The launch mode of the ascent autopilot. See krpc::services::MechJeb::AscentGuidance::launch_mode().
   */
  enum struct AscentLaunchMode {
    /**
     * The autopilot is not performing a timed launch.
     */
    normal = 0,
    /**
     * A timed launch to rendezvous with the target vessel.
     */
    rendezvous = 1,
    /**
     * A timed launch into the plane of the target.
     */
    target_plane = 2,
    /**
     * A timed launch to the target's longitude of the ascending node. See
     * krpc::services::MechJeb::AscentGuidance::launch_to_match_lan().
     */
    match_lan = 3,
    /**
     * A timed launch to a longitude of the ascending node. See
     * krpc::services::MechJeb::AscentGuidance::launch_to_lan().
     */
    lan = 4,
    /**
     * A timed launch of another kind, started from MechJeb's window.
     */
    unknown = 99
  };

  /**
   * The ascent path. See krpc::services::MechJeb::AscentGuidance::ascent_type().
   */
  enum struct AscentType {
    /**
     * The classic ascent path. See krpc::services::MechJeb::AscentGuidance::classic_path().
     */
    classic = 0,
    /**
     * Primer Vector Guidance, for RSS/RO. See krpc::services::MechJeb::AscentGuidance::pvg_settings().
     */
    pvg = 1
  };

  /**
   * An attitude controller of MechJeb. See krpc::services::MechJeb::AttitudeAdjustment::controller().
   */
  enum struct AttitudeController {
    /**
     * MechJeb's original attitude controller.
     */
    mj = 0,
    /**
     * The attitude controller of kOS.
     */
    kos = 1,
    /**
     * A hybrid of the MechJeb and kOS controllers.
     */
    hybrid = 2,
    /**
     * MechJeb's default controller.
     */
    better = 3,
    /**
     * A linear-quadratic regulator.
     */
    lqr = 4
  };

  /**
   * A reference frame of Smart A.S.S. See krpc::services::MechJeb::SmartASS::advanced_reference().
   */
  enum struct AttitudeReference {
    /**
     * The world coordinate system.
     */
    inertial = 0,
    /**
     * Forward is prograde, left is normal and up is radial out.
     */
    orbit = 1,
    /**
     * Forward is the orbital velocity projected onto the surface, and up is the surface normal.
     */
    orbit_horizontal = 2,
    /**
     * Forward is north, left is west and up is the surface normal.
     */
    surface_north = 3,
    /**
     * Forward is the surface velocity, and up is the surface normal perpendicular to it.
     */
    surface_velocity = 4,
    /**
     * Forward is toward the target, and up is the vessel's heading perpendicular to it.
     */
    target = 5,
    /**
     * Forward is the velocity relative to the target.
     */
    relative_velocity = 6,
    /**
     * Forward is the direction the target faces, and up is the target's up.
     */
    target_orientation = 7,
    /**
     * Forward is the burn direction of the next maneuver node.
     */
    maneuver_node = 8,
    /**
     * Forward is the orbital velocity of the body that orbits the sun, and up is radial
     * out of that orbit.
     */
    sun = 9,
    /**
     * Forward is the horizontal surface velocity, and up is the surface normal.
     */
    surface_horizontal = 10
  };

  /**
   * The result of the differential throttle. See
   * krpc::services::MechJeb::ThrustLimiter::differential_throttle_status().
   */
  enum struct DifferentialThrottleStatus {
    /**
     * The throttles balance the thrust.
     */
    success = 0,
    /**
     * All the engines are off.
     */
    all_engines_off = 1,
    /**
     * The vessel needs more engines.
     */
    more_engines_required = 2,
    /**
     * The solver found no solution.
     */
    solver_failed = 3
  };

  /**
   * A direction of Smart A.S.S. See krpc::services::MechJeb::SmartASS::advanced_direction().
   */
  enum struct Direction {
    /**
     * Forward.
     */
    forward = 0,
    /**
     * Back.
     */
    back = 1,
    /**
     * Up.
     */
    up = 2,
    /**
     * Down.
     */
    down = 3,
    /**
     * Right.
     */
    right = 4,
    /**
     * Left.
     */
    left = 5
  };

  /**
   * A throttle limiter. See krpc::services::MechJeb::ThrustLimiter::limiter().
   */
  enum struct LimitMode {
    /**
     * No limiter limits the throttle.
     */
    none = 0,
    /**
     * The terminal velocity limit.
     */
    terminal_velocity = 1,
    /**
     * krpc::services::MechJeb::ThrustLimiter::limit_to_prevent_overheats().
     */
    temperature = 2,
    /**
     * krpc::services::MechJeb::ThrustLimiter::limit_to_prevent_flameout().
     */
    flameout = 3,
    /**
     * krpc::services::MechJeb::ThrustLimiter::limit_acceleration().
     */
    acceleration = 4,
    /**
     * krpc::services::MechJeb::ThrustLimiter::limit_throttle().
     */
    throttle = 5,
    /**
     * krpc::services::MechJeb::ThrustLimiter::limit_dynamic_pressure().
     */
    dynamic_pressure = 6,
    /**
     * krpc::services::MechJeb::ThrustLimiter::limiter_min_throttle().
     */
    min_throttle = 7,
    /**
     * krpc::services::MechJeb::ThrustLimiter::electric_throttle().
     */
    electric = 8,
    /**
     * krpc::services::MechJeb::ThrustLimiter::limit_to_prevent_unstable_ignition().
     */
    unstable_ignition = 9,
    /**
     * krpc::services::MechJeb::ThrustLimiter::auto_rcs_ullaging().
     */
    auto_rcs_ullage = 10
  };

  /**
   * The autopilot mode of Smart A.S.S. See krpc::services::MechJeb::SmartASS::autopilot_mode().
   */
  enum struct SmartASSAutopilotMode {
    /**
     * Off.
     */
    off = 0,
    /**
     * Stop the vessel's rotation.
     */
    kill_rot = 1,
    /**
     * Point at the next maneuver node.
     */
    node = 2,
    /**
     * Point in the direction set by krpc::services::MechJeb::SmartASS::surface_heading(),
     * krpc::services::MechJeb::SmartASS::surface_pitch() and krpc::services::MechJeb::SmartASS::surface_roll().
     */
    surface = 3,
    /**
     * Point orbital prograde.
     */
    prograde = 4,
    /**
     * Point orbital retrograde.
     */
    retrograde = 5,
    /**
     * Point orbit normal.
     */
    normal_plus = 6,
    /**
     * Point orbit anti-normal.
     */
    normal_minus = 7,
    /**
     * Point radially outward.
     */
    radial_plus = 8,
    /**
     * Point radially inward.
     */
    radial_minus = 9,
    /**
     * Point along the velocity relative to the target.
     */
    relative_plus = 10,
    /**
     * Point against the velocity relative to the target.
     */
    relative_minus = 11,
    /**
     * Point at the target.
     */
    target_plus = 12,
    /**
     * Point away from the target.
     */
    target_minus = 13,
    /**
     * Point parallel to the target's orientation. For a docking port, along its axis
     * and away from it.
     */
    parallel_plus = 14,
    /**
     * Point antiparallel to the target's orientation. For a docking port, along its axis
     * and toward it.
     */
    parallel_minus = 15,
    /**
     * Point in the direction set by krpc::services::MechJeb::SmartASS::advanced_reference() and
     * krpc::services::MechJeb::SmartASS::advanced_direction().
     */
    advanced = 16,
    /**
     * Set by MechJeb's autopilots. Cannot be set.
     */
    automatic = 17,
    /**
     * Point along the surface velocity.
     */
    surface_prograde = 18,
    /**
     * Point against the surface velocity.
     */
    surface_retrograde = 19,
    /**
     * Point along the horizontal surface velocity.
     */
    horizontal_plus = 20,
    /**
     * Point against the horizontal surface velocity.
     */
    horizontal_minus = 21,
    /**
     * Point up, normal to the surface.
     */
    vertical_plus = 22
  };

  /**
   * The mode of the Smart A.S.S. window. See krpc::services::MechJeb::SmartASS::interface_mode().
   */
  enum struct SmartASSInterfaceMode {
    /**
     * The orbital modes.
     */
    orbital = 0,
    /**
     * The surface modes.
     */
    surface = 1,
    /**
     * The target modes.
     */
    target = 2,
    /**
     * The advanced mode.
     */
    advanced = 3,
    /**
     * Set by MechJeb's autopilots. Cannot be set.
     */
    automatic = 4
  };

  /**
   * The mode of Smart RCS. See krpc::services::MechJeb::SmartRCS::mode().
   */
  enum struct SmartRCSMode {
    /**
     * Off.
     */
    off = 0,
    /**
     * Hold zero velocity relative to the target.
     */
    zero_relative_velocity = 1,
    /**
     * Hold zero velocity. MechJeb 2.15 removed this mode.
     */
    zero_velocity = 2
  };

  /**
   * The time reference of a maneuver. See krpc::services::MechJeb::TimeSelector::time_reference().
   */
  enum struct TimeReference {
    /**
     * At the optimum time.
     */
    computed = 0,
    /**
     * After krpc::services::MechJeb::TimeSelector::lead_time().
     */
    x_from_now = 1,
    /**
     * At the next apoapsis.
     */
    apoapsis = 2,
    /**
     * At the next periapsis.
     */
    periapsis = 3,
    /**
     * At krpc::services::MechJeb::TimeSelector::circularize_altitude().
     */
    altitude = 4,
    /**
     * At the equatorial ascending node.
     */
    eq_ascending = 5,
    /**
     * At the equatorial descending node.
     */
    eq_descending = 6,
    /**
     * At the next ascending node with the target.
     */
    rel_ascending = 7,
    /**
     * At the next descending node with the target.
     */
    rel_descending = 8,
    /**
     * At the closest approach to the target.
     */
    closest_approach = 9,
    /**
     * At the cheaper of the equatorial ascending and descending nodes.
     */
    eq_highest_ad = 10,
    /**
     * At the nearer of the equatorial ascending and descending nodes.
     */
    eq_nearest_ad = 11,
    /**
     * At the cheaper of the ascending and descending nodes with the target.
     */
    rel_highest_ad = 12,
    /**
     * At the nearer of the ascending and descending nodes with the target.
     */
    rel_nearest_ad = 13
  };

  /**
   * The mode of Translatron. See krpc::services::MechJeb::Translatron::mode().
   */
  enum struct TranslatronMode {
    /**
     * Off.
     */
    off = 0,
    /**
     * Hold the orbital speed.
     */
    keep_orbital = 1,
    /**
     * Hold the surface speed.
     */
    keep_surface = 2,
    /**
     * Hold the vertical speed.
     */
    keep_vertical = 3,
    /**
     * Unused. MechJeb 2.15 has no such mode.
     */
    keep_relative = 4,
    /**
     * Set by MechJeb's autopilots. Cannot be set.
     */
    direct = 5
  };

  /**
   * The Aircraft Approach and Autoland window.
   */
  MechJeb::AircraftApproach aircraft_approach();

  /**
   * The Aircraft Autopilot window.
   */
  MechJeb::AircraftAutopilot aircraft_autopilot();

  /**
   * The Ascent Guidance window.
   */
  MechJeb::AscentGuidance ascent_guidance();

  /**
   * The Attitude Adjustment window.
   */
  MechJeb::AttitudeAdjustment attitude_adjustment();

  /**
   * Whether MechJeb is installed.
   */
  bool available();

  /**
   * The Docking Autopilot window.
   */
  MechJeb::DockingAutopilot docking_autopilot();

  /**
   * The Landing Guidance window.
   */
  MechJeb::LandingGuidance landing_guidance();

  /**
   * The Maneuver Planner window.
   */
  MechJeb::ManeuverPlanner maneuver_planner();

  /**
   * Whether the active vessel has MechJeb.
   */
  bool ready();

  /**
   * The Rendezvous Autopilot window.
   */
  MechJeb::RendezvousAutopilot rendezvous_autopilot();

  /**
   * The Rover Autopilot window.
   */
  MechJeb::RoverAutopilot rover_autopilot();

  /**
   * The Smart A.S.S. window.
   */
  MechJeb::SmartASS smart_ass();

  /**
   * The Smart RCS window.
   */
  MechJeb::SmartRCS smart_rcs();

  /**
   * The target controller, which holds MechJeb's target.
   */
  MechJeb::TargetController target_controller();

  /**
   * The Translatron window.
   */
  MechJeb::Translatron translatron();

  /**
   * The Utilities window.
   */
  MechJeb::Utilities utilities();

  ::krpc::Stream<MechJeb::AircraftApproach> aircraft_approach_stream();

  ::krpc::Stream<MechJeb::AircraftAutopilot> aircraft_autopilot_stream();

  ::krpc::Stream<MechJeb::AscentGuidance> ascent_guidance_stream();

  ::krpc::Stream<MechJeb::AttitudeAdjustment> attitude_adjustment_stream();

  ::krpc::Stream<bool> available_stream();

  ::krpc::Stream<MechJeb::DockingAutopilot> docking_autopilot_stream();

  ::krpc::Stream<MechJeb::LandingGuidance> landing_guidance_stream();

  ::krpc::Stream<MechJeb::ManeuverPlanner> maneuver_planner_stream();

  ::krpc::Stream<bool> ready_stream();

  ::krpc::Stream<MechJeb::RendezvousAutopilot> rendezvous_autopilot_stream();

  ::krpc::Stream<MechJeb::RoverAutopilot> rover_autopilot_stream();

  ::krpc::Stream<MechJeb::SmartASS> smart_ass_stream();

  ::krpc::Stream<MechJeb::SmartRCS> smart_rcs_stream();

  ::krpc::Stream<MechJeb::TargetController> target_controller_stream();

  ::krpc::Stream<MechJeb::Translatron> translatron_stream();

  ::krpc::Stream<MechJeb::Utilities> utilities_stream();

  ::krpc::schema::ProcedureCall aircraft_approach_call();

  ::krpc::schema::ProcedureCall aircraft_autopilot_call();

  ::krpc::schema::ProcedureCall ascent_guidance_call();

  ::krpc::schema::ProcedureCall attitude_adjustment_call();

  ::krpc::schema::ProcedureCall available_call();

  ::krpc::schema::ProcedureCall docking_autopilot_call();

  ::krpc::schema::ProcedureCall landing_guidance_call();

  ::krpc::schema::ProcedureCall maneuver_planner_call();

  ::krpc::schema::ProcedureCall ready_call();

  ::krpc::schema::ProcedureCall rendezvous_autopilot_call();

  ::krpc::schema::ProcedureCall rover_autopilot_call();

  ::krpc::schema::ProcedureCall smart_ass_call();

  ::krpc::schema::ProcedureCall smart_rcs_call();

  ::krpc::schema::ProcedureCall target_controller_call();

  ::krpc::schema::ProcedureCall translatron_call();

  ::krpc::schema::ProcedureCall utilities_call();

  static ::krpc::schema::ProcedureCall aircraft_approach_call_template();

  static ::krpc::schema::ProcedureCall aircraft_autopilot_call_template();

  static ::krpc::schema::ProcedureCall ascent_guidance_call_template();

  static ::krpc::schema::ProcedureCall attitude_adjustment_call_template();

  static ::krpc::schema::ProcedureCall available_call_template();

  static ::krpc::schema::ProcedureCall docking_autopilot_call_template();

  static ::krpc::schema::ProcedureCall landing_guidance_call_template();

  static ::krpc::schema::ProcedureCall maneuver_planner_call_template();

  static ::krpc::schema::ProcedureCall ready_call_template();

  static ::krpc::schema::ProcedureCall rendezvous_autopilot_call_template();

  static ::krpc::schema::ProcedureCall rover_autopilot_call_template();

  static ::krpc::schema::ProcedureCall smart_ass_call_template();

  static ::krpc::schema::ProcedureCall smart_rcs_call_template();

  static ::krpc::schema::ProcedureCall target_controller_call_template();

  static ::krpc::schema::ProcedureCall translatron_call_template();

  static ::krpc::schema::ProcedureCall utilities_call_template();

  /**
   * The Aircraft Approach and Autoland window, which lands a plane on a runway.
   */
  class AircraftApproach : public ::krpc::RemoteObject<AircraftApproach> {
   public:
    AircraftApproach();
    AircraftApproach(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Stop the autoland.
     */
    void abort();

    /**
     * Land on the runway. Throws an exception if there is no runway on the body the vessel
     * is at.
     */
    void autoland();

    /**
     * The speed of the approach, in m/s.
     */
    double approach_speed();

    /**
     * The speed of the approach, in m/s.
     */
    void set_approach_speed(double value);

    /**
     * Whether to brake as soon as the vessel is landed.
     */
    bool brake_as_soon_as_landed();

    /**
     * Whether to brake as soon as the vessel is landed.
     */
    void set_brake_as_soon_as_landed(bool value);

    /**
     * The distance to the start of the runway, in meters.
     */
    double distance_to_runway();

    /**
     * Whether the autoland is running.
     */
    bool enabled();

    /**
     * Whether to reverse the thrust at touchdown, on engines that can.
     */
    bool engage_reverse_if_available();

    /**
     * Whether to reverse the thrust at touchdown, on engines that can.
     */
    void set_engage_reverse_if_available(bool value);

    /**
     * The glideslope of the approach, in degrees.
     */
    double glideslope();

    /**
     * The glideslope of the approach, in degrees.
     */
    void set_glideslope(double value);

    /**
     * The name of the runway to land on. Throws an exception if there is no runway on the
     * body the vessel is at, or when set to the name of no such runway.
     */
    std::string runway();

    /**
     * The name of the runway to land on. Throws an exception if there is no runway on the
     * body the vessel is at, or when set to the name of no such runway.
     */
    void set_runway(std::string value);

    /**
     * The names of the runways on the body the vessel is at.
     */
    std::vector<std::string> runways();

    /**
     * The stage of the approach, as MechJeb's window describes it.
     */
    std::string state();

    /**
     * The speed at touchdown, in m/s.
     */
    double touchdown_speed();

    /**
     * The speed at touchdown, in m/s.
     */
    void set_touchdown_speed(double value);

    ::krpc::Stream<void> abort_stream();

    ::krpc::Stream<void> autoland_stream();

    ::krpc::Stream<double> approach_speed_stream();

    ::krpc::Stream<bool> brake_as_soon_as_landed_stream();

    ::krpc::Stream<double> distance_to_runway_stream();

    ::krpc::Stream<bool> enabled_stream();

    ::krpc::Stream<bool> engage_reverse_if_available_stream();

    ::krpc::Stream<double> glideslope_stream();

    ::krpc::Stream<std::string> runway_stream();

    ::krpc::Stream<std::vector<std::string>> runways_stream();

    ::krpc::Stream<std::string> state_stream();

    ::krpc::Stream<double> touchdown_speed_stream();

    ::krpc::schema::ProcedureCall abort_call();

    ::krpc::schema::ProcedureCall autoland_call();

    ::krpc::schema::ProcedureCall approach_speed_call();

    ::krpc::schema::ProcedureCall set_approach_speed_call(double value);

    ::krpc::schema::ProcedureCall brake_as_soon_as_landed_call();

    ::krpc::schema::ProcedureCall set_brake_as_soon_as_landed_call(bool value);

    ::krpc::schema::ProcedureCall distance_to_runway_call();

    ::krpc::schema::ProcedureCall enabled_call();

    ::krpc::schema::ProcedureCall engage_reverse_if_available_call();

    ::krpc::schema::ProcedureCall set_engage_reverse_if_available_call(bool value);

    ::krpc::schema::ProcedureCall glideslope_call();

    ::krpc::schema::ProcedureCall set_glideslope_call(double value);

    ::krpc::schema::ProcedureCall runway_call();

    ::krpc::schema::ProcedureCall set_runway_call(std::string value);

    ::krpc::schema::ProcedureCall runways_call();

    ::krpc::schema::ProcedureCall state_call();

    ::krpc::schema::ProcedureCall touchdown_speed_call();

    ::krpc::schema::ProcedureCall set_touchdown_speed_call(double value);

    static ::krpc::schema::ProcedureCall abort_call_template();

    static ::krpc::schema::ProcedureCall autoland_call_template();

    static ::krpc::schema::ProcedureCall approach_speed_call_template();

    static ::krpc::schema::ProcedureCall set_approach_speed_call_template();

    static ::krpc::schema::ProcedureCall brake_as_soon_as_landed_call_template();

    static ::krpc::schema::ProcedureCall set_brake_as_soon_as_landed_call_template();

    static ::krpc::schema::ProcedureCall distance_to_runway_call_template();

    static ::krpc::schema::ProcedureCall enabled_call_template();

    static ::krpc::schema::ProcedureCall engage_reverse_if_available_call_template();

    static ::krpc::schema::ProcedureCall set_engage_reverse_if_available_call_template();

    static ::krpc::schema::ProcedureCall glideslope_call_template();

    static ::krpc::schema::ProcedureCall set_glideslope_call_template();

    static ::krpc::schema::ProcedureCall runway_call_template();

    static ::krpc::schema::ProcedureCall set_runway_call_template();

    static ::krpc::schema::ProcedureCall runways_call_template();

    static ::krpc::schema::ProcedureCall state_call_template();

    static ::krpc::schema::ProcedureCall touchdown_speed_call_template();

    static ::krpc::schema::ProcedureCall set_touchdown_speed_call_template();
  };

  /**
   * The Aircraft Autopilot window, which holds a heading, altitude, vertical speed, roll and speed.
   */
  class AircraftAutopilot : public ::krpc::RemoteObject<AircraftAutopilot> {
   public:
    AircraftAutopilot();
    AircraftAutopilot(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The derivative gain of the speed controller.
     */
    double acc_kd();

    /**
     * The derivative gain of the speed controller.
     */
    void set_acc_kd(double value);

    /**
     * The integral gain of the speed controller.
     */
    double acc_ki();

    /**
     * The integral gain of the speed controller.
     */
    void set_acc_ki(double value);

    /**
     * The proportional gain of the speed controller.
     */
    double acc_kp();

    /**
     * The proportional gain of the speed controller.
     */
    void set_acc_kp(double value);

    /**
     * Whether the autopilot holds the altitude.
     */
    bool altitude_hold_enabled();

    /**
     * Whether the autopilot holds the altitude.
     */
    void set_altitude_hold_enabled(bool value);

    /**
     * The target altitude, in meters.
     */
    double altitude_target();

    /**
     * The target altitude, in meters.
     */
    void set_altitude_target(double value);

    /**
     * The bank angle of a turn, in degrees.
     */
    double bank_angle();

    /**
     * The bank angle of a turn, in degrees.
     */
    void set_bank_angle(double value);

    /**
     * Whether the module is enabled.
     */
    bool enabled();

    /**
     * Whether the module is enabled.
     */
    void set_enabled(bool value);

    /**
     * Whether the autopilot holds the heading.
     */
    bool heading_hold_enabled();

    /**
     * Whether the autopilot holds the heading.
     */
    void set_heading_hold_enabled(bool value);

    /**
     * The target heading, in degrees.
     */
    double heading_target();

    /**
     * The target heading, in degrees.
     */
    void set_heading_target(double value);

    /**
     * The derivative gain of the pitch controller.
     */
    double pit_kd();

    /**
     * The derivative gain of the pitch controller.
     */
    void set_pit_kd(double value);

    /**
     * The integral gain of the pitch controller.
     */
    double pit_ki();

    /**
     * The integral gain of the pitch controller.
     */
    void set_pit_ki(double value);

    /**
     * The proportional gain of the pitch controller.
     */
    double pit_kp();

    /**
     * The proportional gain of the pitch controller.
     */
    void set_pit_kp(double value);

    /**
     * The largest pitch down, in degrees.
     */
    double pitch_down_limit();

    /**
     * The largest pitch down, in degrees.
     */
    void set_pitch_down_limit(double value);

    /**
     * The largest pitch up, in degrees.
     */
    double pitch_up_limit();

    /**
     * The largest pitch up, in degrees.
     */
    void set_pitch_up_limit(double value);

    /**
     * The derivative gain of the roll controller.
     */
    double rol_kd();

    /**
     * The derivative gain of the roll controller.
     */
    void set_rol_kd(double value);

    /**
     * The integral gain of the roll controller.
     */
    double rol_ki();

    /**
     * The integral gain of the roll controller.
     */
    void set_rol_ki(double value);

    /**
     * The proportional gain of the roll controller.
     */
    double rol_kp();

    /**
     * The proportional gain of the roll controller.
     */
    void set_rol_kp(double value);

    /**
     * Whether the autopilot holds the roll.
     */
    bool roll_hold_enabled();

    /**
     * Whether the autopilot holds the roll.
     */
    void set_roll_hold_enabled(bool value);

    /**
     * The largest roll, in degrees.
     */
    double roll_limit();

    /**
     * The largest roll, in degrees.
     */
    void set_roll_limit(double value);

    /**
     * The target roll, in degrees.
     */
    double roll_target();

    /**
     * The target roll, in degrees.
     */
    void set_roll_target(double value);

    /**
     * Whether the autopilot holds the speed.
     */
    bool speed_hold_enabled();

    /**
     * Whether the autopilot holds the speed.
     */
    void set_speed_hold_enabled(bool value);

    /**
     * The target speed, in m/s.
     */
    double speed_target();

    /**
     * The target speed, in m/s.
     */
    void set_speed_target(double value);

    /**
     * Whether the autopilot holds the vertical speed.
     */
    bool vert_speed_hold_enabled();

    /**
     * Whether the autopilot holds the vertical speed.
     */
    void set_vert_speed_hold_enabled(bool value);

    /**
     * The target vertical speed, in m/s.
     */
    double vert_speed_target();

    /**
     * The target vertical speed, in m/s.
     */
    void set_vert_speed_target(double value);

    /**
     * The derivative gain of the yaw controller.
     */
    double yaw_kd();

    /**
     * The derivative gain of the yaw controller.
     */
    void set_yaw_kd(double value);

    /**
     * The integral gain of the yaw controller.
     */
    double yaw_ki();

    /**
     * The integral gain of the yaw controller.
     */
    void set_yaw_ki(double value);

    /**
     * The proportional gain of the yaw controller.
     */
    double yaw_kp();

    /**
     * The proportional gain of the yaw controller.
     */
    void set_yaw_kp(double value);

    /**
     * The largest yaw, in degrees.
     */
    double yaw_limit();

    /**
     * The largest yaw, in degrees.
     */
    void set_yaw_limit(double value);

    ::krpc::Stream<double> acc_kd_stream();

    ::krpc::Stream<double> acc_ki_stream();

    ::krpc::Stream<double> acc_kp_stream();

    ::krpc::Stream<bool> altitude_hold_enabled_stream();

    ::krpc::Stream<double> altitude_target_stream();

    ::krpc::Stream<double> bank_angle_stream();

    ::krpc::Stream<bool> enabled_stream();

    ::krpc::Stream<bool> heading_hold_enabled_stream();

    ::krpc::Stream<double> heading_target_stream();

    ::krpc::Stream<double> pit_kd_stream();

    ::krpc::Stream<double> pit_ki_stream();

    ::krpc::Stream<double> pit_kp_stream();

    ::krpc::Stream<double> pitch_down_limit_stream();

    ::krpc::Stream<double> pitch_up_limit_stream();

    ::krpc::Stream<double> rol_kd_stream();

    ::krpc::Stream<double> rol_ki_stream();

    ::krpc::Stream<double> rol_kp_stream();

    ::krpc::Stream<bool> roll_hold_enabled_stream();

    ::krpc::Stream<double> roll_limit_stream();

    ::krpc::Stream<double> roll_target_stream();

    ::krpc::Stream<bool> speed_hold_enabled_stream();

    ::krpc::Stream<double> speed_target_stream();

    ::krpc::Stream<bool> vert_speed_hold_enabled_stream();

    ::krpc::Stream<double> vert_speed_target_stream();

    ::krpc::Stream<double> yaw_kd_stream();

    ::krpc::Stream<double> yaw_ki_stream();

    ::krpc::Stream<double> yaw_kp_stream();

    ::krpc::Stream<double> yaw_limit_stream();

    ::krpc::schema::ProcedureCall acc_kd_call();

    ::krpc::schema::ProcedureCall set_acc_kd_call(double value);

    ::krpc::schema::ProcedureCall acc_ki_call();

    ::krpc::schema::ProcedureCall set_acc_ki_call(double value);

    ::krpc::schema::ProcedureCall acc_kp_call();

    ::krpc::schema::ProcedureCall set_acc_kp_call(double value);

    ::krpc::schema::ProcedureCall altitude_hold_enabled_call();

    ::krpc::schema::ProcedureCall set_altitude_hold_enabled_call(bool value);

    ::krpc::schema::ProcedureCall altitude_target_call();

    ::krpc::schema::ProcedureCall set_altitude_target_call(double value);

    ::krpc::schema::ProcedureCall bank_angle_call();

    ::krpc::schema::ProcedureCall set_bank_angle_call(double value);

    ::krpc::schema::ProcedureCall enabled_call();

    ::krpc::schema::ProcedureCall set_enabled_call(bool value);

    ::krpc::schema::ProcedureCall heading_hold_enabled_call();

    ::krpc::schema::ProcedureCall set_heading_hold_enabled_call(bool value);

    ::krpc::schema::ProcedureCall heading_target_call();

    ::krpc::schema::ProcedureCall set_heading_target_call(double value);

    ::krpc::schema::ProcedureCall pit_kd_call();

    ::krpc::schema::ProcedureCall set_pit_kd_call(double value);

    ::krpc::schema::ProcedureCall pit_ki_call();

    ::krpc::schema::ProcedureCall set_pit_ki_call(double value);

    ::krpc::schema::ProcedureCall pit_kp_call();

    ::krpc::schema::ProcedureCall set_pit_kp_call(double value);

    ::krpc::schema::ProcedureCall pitch_down_limit_call();

    ::krpc::schema::ProcedureCall set_pitch_down_limit_call(double value);

    ::krpc::schema::ProcedureCall pitch_up_limit_call();

    ::krpc::schema::ProcedureCall set_pitch_up_limit_call(double value);

    ::krpc::schema::ProcedureCall rol_kd_call();

    ::krpc::schema::ProcedureCall set_rol_kd_call(double value);

    ::krpc::schema::ProcedureCall rol_ki_call();

    ::krpc::schema::ProcedureCall set_rol_ki_call(double value);

    ::krpc::schema::ProcedureCall rol_kp_call();

    ::krpc::schema::ProcedureCall set_rol_kp_call(double value);

    ::krpc::schema::ProcedureCall roll_hold_enabled_call();

    ::krpc::schema::ProcedureCall set_roll_hold_enabled_call(bool value);

    ::krpc::schema::ProcedureCall roll_limit_call();

    ::krpc::schema::ProcedureCall set_roll_limit_call(double value);

    ::krpc::schema::ProcedureCall roll_target_call();

    ::krpc::schema::ProcedureCall set_roll_target_call(double value);

    ::krpc::schema::ProcedureCall speed_hold_enabled_call();

    ::krpc::schema::ProcedureCall set_speed_hold_enabled_call(bool value);

    ::krpc::schema::ProcedureCall speed_target_call();

    ::krpc::schema::ProcedureCall set_speed_target_call(double value);

    ::krpc::schema::ProcedureCall vert_speed_hold_enabled_call();

    ::krpc::schema::ProcedureCall set_vert_speed_hold_enabled_call(bool value);

    ::krpc::schema::ProcedureCall vert_speed_target_call();

    ::krpc::schema::ProcedureCall set_vert_speed_target_call(double value);

    ::krpc::schema::ProcedureCall yaw_kd_call();

    ::krpc::schema::ProcedureCall set_yaw_kd_call(double value);

    ::krpc::schema::ProcedureCall yaw_ki_call();

    ::krpc::schema::ProcedureCall set_yaw_ki_call(double value);

    ::krpc::schema::ProcedureCall yaw_kp_call();

    ::krpc::schema::ProcedureCall set_yaw_kp_call(double value);

    ::krpc::schema::ProcedureCall yaw_limit_call();

    ::krpc::schema::ProcedureCall set_yaw_limit_call(double value);

    static ::krpc::schema::ProcedureCall acc_kd_call_template();

    static ::krpc::schema::ProcedureCall set_acc_kd_call_template();

    static ::krpc::schema::ProcedureCall acc_ki_call_template();

    static ::krpc::schema::ProcedureCall set_acc_ki_call_template();

    static ::krpc::schema::ProcedureCall acc_kp_call_template();

    static ::krpc::schema::ProcedureCall set_acc_kp_call_template();

    static ::krpc::schema::ProcedureCall altitude_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall set_altitude_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall altitude_target_call_template();

    static ::krpc::schema::ProcedureCall set_altitude_target_call_template();

    static ::krpc::schema::ProcedureCall bank_angle_call_template();

    static ::krpc::schema::ProcedureCall set_bank_angle_call_template();

    static ::krpc::schema::ProcedureCall enabled_call_template();

    static ::krpc::schema::ProcedureCall set_enabled_call_template();

    static ::krpc::schema::ProcedureCall heading_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall set_heading_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall heading_target_call_template();

    static ::krpc::schema::ProcedureCall set_heading_target_call_template();

    static ::krpc::schema::ProcedureCall pit_kd_call_template();

    static ::krpc::schema::ProcedureCall set_pit_kd_call_template();

    static ::krpc::schema::ProcedureCall pit_ki_call_template();

    static ::krpc::schema::ProcedureCall set_pit_ki_call_template();

    static ::krpc::schema::ProcedureCall pit_kp_call_template();

    static ::krpc::schema::ProcedureCall set_pit_kp_call_template();

    static ::krpc::schema::ProcedureCall pitch_down_limit_call_template();

    static ::krpc::schema::ProcedureCall set_pitch_down_limit_call_template();

    static ::krpc::schema::ProcedureCall pitch_up_limit_call_template();

    static ::krpc::schema::ProcedureCall set_pitch_up_limit_call_template();

    static ::krpc::schema::ProcedureCall rol_kd_call_template();

    static ::krpc::schema::ProcedureCall set_rol_kd_call_template();

    static ::krpc::schema::ProcedureCall rol_ki_call_template();

    static ::krpc::schema::ProcedureCall set_rol_ki_call_template();

    static ::krpc::schema::ProcedureCall rol_kp_call_template();

    static ::krpc::schema::ProcedureCall set_rol_kp_call_template();

    static ::krpc::schema::ProcedureCall roll_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall set_roll_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall roll_limit_call_template();

    static ::krpc::schema::ProcedureCall set_roll_limit_call_template();

    static ::krpc::schema::ProcedureCall roll_target_call_template();

    static ::krpc::schema::ProcedureCall set_roll_target_call_template();

    static ::krpc::schema::ProcedureCall speed_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall set_speed_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall speed_target_call_template();

    static ::krpc::schema::ProcedureCall set_speed_target_call_template();

    static ::krpc::schema::ProcedureCall vert_speed_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall set_vert_speed_hold_enabled_call_template();

    static ::krpc::schema::ProcedureCall vert_speed_target_call_template();

    static ::krpc::schema::ProcedureCall set_vert_speed_target_call_template();

    static ::krpc::schema::ProcedureCall yaw_kd_call_template();

    static ::krpc::schema::ProcedureCall set_yaw_kd_call_template();

    static ::krpc::schema::ProcedureCall yaw_ki_call_template();

    static ::krpc::schema::ProcedureCall set_yaw_ki_call_template();

    static ::krpc::schema::ProcedureCall yaw_kp_call_template();

    static ::krpc::schema::ProcedureCall set_yaw_kp_call_template();

    static ::krpc::schema::ProcedureCall yaw_limit_call_template();

    static ::krpc::schema::ProcedureCall set_yaw_limit_call_template();
  };

  /**
   * The Ascent Guidance window, which flies the vessel to orbit.
   *
   * See the <a href="https://github.com/MuMech/MechJeb2/wiki/Ascent-Guidance">MechJeb wiki</a>
   * for how to set up this autopilot.
   */
  class AscentGuidance : public ::krpc::RemoteObject<AscentGuidance> {
   public:
    AscentGuidance();
    AscentGuidance(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Abort a timed launch that has not started yet. Throws an exception if the launch mode
     * is krpc::services::MechJeb::AscentLaunchMode::unknown.
     */
    void abort_timed_launch();

    /**
     * Launch into the plane with longitude of the ascending node krpc::services::MechJeb::AscentGuidance::desired_lan()
     * and inclination krpc::services::MechJeb::AscentGuidance::desired_inclination(). Throws an exception if the ascent
     * path is not krpc::services::MechJeb::AscentType::pvg.
     */
    void launch_to_lan();

    /**
     * Launch into the plane of the target, at the time the target's longitude of the
     * ascending node, less krpc::services::MechJeb::AscentGuidance::launch_lan_difference(), passes overhead. Keeps
     * krpc::services::MechJeb::AscentGuidance::desired_inclination(). Throws an exception if there is no target, or the
     * ascent path is not krpc::services::MechJeb::AscentType::pvg.
     */
    void launch_to_match_lan();

    /**
     * Launch to rendezvous with the target. Throws an exception if there is no target, or
     * the ascent path is PVG.
     */
    void launch_to_rendezvous();

    /**
     * Launch into the plane of the target. Throws an exception if there is no target.
     */
    void launch_to_target_plane();

    /**
     * The ascent path.
     */
    MechJeb::AscentType ascent_type();

    /**
     * The ascent path.
     */
    void set_ascent_type(MechJeb::AscentType value);

    /**
     * Whether the orbit is attached at krpc::services::MechJeb::AscentGuidance::desired_attach_alt().
     *
     * Applies on the krpc::services::MechJeb::AscentType::pvg path, with an early shutoff stage, set by
     * krpc::services::MechJeb::PVGSettings::optimize_stage_flag() and krpc::services::MechJeb::PVGSettings::optimize_stage().
     * Without one, MechJeb always attaches the orbit.
     */
    bool attach_alt_flag();

    /**
     * Whether the orbit is attached at krpc::services::MechJeb::AscentGuidance::desired_attach_alt().
     *
     * Applies on the krpc::services::MechJeb::AscentType::pvg path, with an early shutoff stage, set by
     * krpc::services::MechJeb::PVGSettings::optimize_stage_flag() and krpc::services::MechJeb::PVGSettings::optimize_stage().
     * Without one, MechJeb always attaches the orbit.
     */
    void set_attach_alt_flag(bool value);

    /**
     * The Ascent Path Editor window, with the settings of the
     * krpc::services::MechJeb::AscentType::classic path.
     */
    MechJeb::ClassicPath classic_path();

    /**
     * The target apoapsis, in meters.
     *
     * Applies on the krpc::services::MechJeb::AscentType::pvg path.
     */
    double desired_apoapsis();

    /**
     * The target apoapsis, in meters.
     *
     * Applies on the krpc::services::MechJeb::AscentType::pvg path.
     */
    void set_desired_apoapsis(double value);

    /**
     * The altitude at which the orbit is attached, in meters.
     *
     * Applies on the krpc::services::MechJeb::AscentType::pvg path. Requires krpc::services::MechJeb::AscentGuidance::attach_alt_flag(),
     * unless there is no early shutoff stage. See krpc::services::MechJeb::PVGSettings::optimize_stage().
     */
    double desired_attach_alt();

    /**
     * The altitude at which the orbit is attached, in meters.
     *
     * Applies on the krpc::services::MechJeb::AscentType::pvg path. Requires krpc::services::MechJeb::AscentGuidance::attach_alt_flag(),
     * unless there is no early shutoff stage. See krpc::services::MechJeb::PVGSettings::optimize_stage().
     */
    void set_desired_attach_alt(double value);

    /**
     * The flight path angle at orbit insertion, in degrees.
     *
     * Applies on the krpc::services::MechJeb::AscentType::pvg path, when there is no early shutoff
     * stage. See krpc::services::MechJeb::PVGSettings::optimize_stage().
     */
    double desired_fpa();

    /**
     * The flight path angle at orbit insertion, in degrees.
     *
     * Applies on the krpc::services::MechJeb::AscentType::pvg path, when there is no early shutoff
     * stage. See krpc::services::MechJeb::PVGSettings::optimize_stage().
     */
    void set_desired_fpa(double value);

    /**
     * The inclination of the final circular orbit, in degrees.
     */
    double desired_inclination();

    /**
     * The inclination of the final circular orbit, in degrees.
     */
    void set_desired_inclination(double value);

    /**
     * The longitude of the ascending node of a launch to a LAN, in degrees.
     * See krpc::services::MechJeb::AscentGuidance::launch_to_lan().
     */
    double desired_lan();

    /**
     * The longitude of the ascending node of a launch to a LAN, in degrees.
     * See krpc::services::MechJeb::AscentGuidance::launch_to_lan().
     */
    void set_desired_lan(double value);

    /**
     * The altitude of the final circular orbit, in meters.
     */
    double desired_orbit_altitude();

    /**
     * The altitude of the final circular orbit, in meters.
     */
    void set_desired_orbit_altitude(double value);

    /**
     * Whether the module is enabled.
     */
    bool enabled();

    /**
     * Whether the module is enabled.
     */
    void set_enabled(bool value);

    /**
     * The difference from the target's longitude of the ascending node of a launch into the
     * target's plane, in degrees.
     */
    double launch_lan_difference();

    /**
     * The difference from the target's longitude of the ascending node of a launch into the
     * target's plane, in degrees.
     */
    void set_launch_lan_difference(double value);

    /**
     * The launch mode, which gives whether the autopilot is waiting for a timed launch.
     */
    MechJeb::AscentLaunchMode launch_mode();

    /**
     * The phase angle to the target of a launch to rendezvous, in degrees.
     */
    double launch_phase_angle();

    /**
     * The phase angle to the target of a launch to rendezvous, in degrees.
     */
    void set_launch_phase_angle(double value);

    /**
     * Whether a timed launch launches at once, rather than at the time it computes.
     */
    bool override_warp_to_plane();

    /**
     * Whether a timed launch launches at once, rather than at the time it computes.
     */
    void set_override_warp_to_plane(bool value);

    /**
     * The PVG Settings window, with the settings of the krpc::services::MechJeb::AscentType::pvg path.
     */
    MechJeb::PVGSettings pvg_settings();

    /**
     * The Ascent Settings window.
     */
    MechJeb::AscentSettings settings();

    /**
     * The autopilot status, which depends on the selected ascent path.
     */
    std::string status();

    /**
     * The time before a timed launch at which time warp stops, in seconds.
     */
    int32_t warp_count_down();

    /**
     * The time before a timed launch at which time warp stops, in seconds.
     */
    void set_warp_count_down(int32_t value);

    ::krpc::Stream<void> abort_timed_launch_stream();

    ::krpc::Stream<void> launch_to_lan_stream();

    ::krpc::Stream<void> launch_to_match_lan_stream();

    ::krpc::Stream<void> launch_to_rendezvous_stream();

    ::krpc::Stream<void> launch_to_target_plane_stream();

    ::krpc::Stream<MechJeb::AscentType> ascent_type_stream();

    ::krpc::Stream<bool> attach_alt_flag_stream();

    ::krpc::Stream<MechJeb::ClassicPath> classic_path_stream();

    ::krpc::Stream<double> desired_apoapsis_stream();

    ::krpc::Stream<double> desired_attach_alt_stream();

    ::krpc::Stream<double> desired_fpa_stream();

    ::krpc::Stream<double> desired_inclination_stream();

    ::krpc::Stream<double> desired_lan_stream();

    ::krpc::Stream<double> desired_orbit_altitude_stream();

    ::krpc::Stream<bool> enabled_stream();

    ::krpc::Stream<double> launch_lan_difference_stream();

    ::krpc::Stream<MechJeb::AscentLaunchMode> launch_mode_stream();

    ::krpc::Stream<double> launch_phase_angle_stream();

    ::krpc::Stream<bool> override_warp_to_plane_stream();

    ::krpc::Stream<MechJeb::PVGSettings> pvg_settings_stream();

    ::krpc::Stream<MechJeb::AscentSettings> settings_stream();

    ::krpc::Stream<std::string> status_stream();

    ::krpc::Stream<int32_t> warp_count_down_stream();

    ::krpc::schema::ProcedureCall abort_timed_launch_call();

    ::krpc::schema::ProcedureCall launch_to_lan_call();

    ::krpc::schema::ProcedureCall launch_to_match_lan_call();

    ::krpc::schema::ProcedureCall launch_to_rendezvous_call();

    ::krpc::schema::ProcedureCall launch_to_target_plane_call();

    ::krpc::schema::ProcedureCall ascent_type_call();

    ::krpc::schema::ProcedureCall set_ascent_type_call(MechJeb::AscentType value);

    ::krpc::schema::ProcedureCall attach_alt_flag_call();

    ::krpc::schema::ProcedureCall set_attach_alt_flag_call(bool value);

    ::krpc::schema::ProcedureCall classic_path_call();

    ::krpc::schema::ProcedureCall desired_apoapsis_call();

    ::krpc::schema::ProcedureCall set_desired_apoapsis_call(double value);

    ::krpc::schema::ProcedureCall desired_attach_alt_call();

    ::krpc::schema::ProcedureCall set_desired_attach_alt_call(double value);

    ::krpc::schema::ProcedureCall desired_fpa_call();

    ::krpc::schema::ProcedureCall set_desired_fpa_call(double value);

    ::krpc::schema::ProcedureCall desired_inclination_call();

    ::krpc::schema::ProcedureCall set_desired_inclination_call(double value);

    ::krpc::schema::ProcedureCall desired_lan_call();

    ::krpc::schema::ProcedureCall set_desired_lan_call(double value);

    ::krpc::schema::ProcedureCall desired_orbit_altitude_call();

    ::krpc::schema::ProcedureCall set_desired_orbit_altitude_call(double value);

    ::krpc::schema::ProcedureCall enabled_call();

    ::krpc::schema::ProcedureCall set_enabled_call(bool value);

    ::krpc::schema::ProcedureCall launch_lan_difference_call();

    ::krpc::schema::ProcedureCall set_launch_lan_difference_call(double value);

    ::krpc::schema::ProcedureCall launch_mode_call();

    ::krpc::schema::ProcedureCall launch_phase_angle_call();

    ::krpc::schema::ProcedureCall set_launch_phase_angle_call(double value);

    ::krpc::schema::ProcedureCall override_warp_to_plane_call();

    ::krpc::schema::ProcedureCall set_override_warp_to_plane_call(bool value);

    ::krpc::schema::ProcedureCall pvg_settings_call();

    ::krpc::schema::ProcedureCall settings_call();

    ::krpc::schema::ProcedureCall status_call();

    ::krpc::schema::ProcedureCall warp_count_down_call();

    ::krpc::schema::ProcedureCall set_warp_count_down_call(int32_t value);

    static ::krpc::schema::ProcedureCall abort_timed_launch_call_template();

    static ::krpc::schema::ProcedureCall launch_to_lan_call_template();

    static ::krpc::schema::ProcedureCall launch_to_match_lan_call_template();

    static ::krpc::schema::ProcedureCall launch_to_rendezvous_call_template();

    static ::krpc::schema::ProcedureCall launch_to_target_plane_call_template();

    static ::krpc::schema::ProcedureCall ascent_type_call_template();

    static ::krpc::schema::ProcedureCall set_ascent_type_call_template();

    static ::krpc::schema::ProcedureCall attach_alt_flag_call_template();

    static ::krpc::schema::ProcedureCall set_attach_alt_flag_call_template();

    static ::krpc::schema::ProcedureCall classic_path_call_template();

    static ::krpc::schema::ProcedureCall desired_apoapsis_call_template();

    static ::krpc::schema::ProcedureCall set_desired_apoapsis_call_template();

    static ::krpc::schema::ProcedureCall desired_attach_alt_call_template();

    static ::krpc::schema::ProcedureCall set_desired_attach_alt_call_template();

    static ::krpc::schema::ProcedureCall desired_fpa_call_template();

    static ::krpc::schema::ProcedureCall set_desired_fpa_call_template();

    static ::krpc::schema::ProcedureCall desired_inclination_call_template();

    static ::krpc::schema::ProcedureCall set_desired_inclination_call_template();

    static ::krpc::schema::ProcedureCall desired_lan_call_template();

    static ::krpc::schema::ProcedureCall set_desired_lan_call_template();

    static ::krpc::schema::ProcedureCall desired_orbit_altitude_call_template();

    static ::krpc::schema::ProcedureCall set_desired_orbit_altitude_call_template();

    static ::krpc::schema::ProcedureCall enabled_call_template();

    static ::krpc::schema::ProcedureCall set_enabled_call_template();

    static ::krpc::schema::ProcedureCall launch_lan_difference_call_template();

    static ::krpc::schema::ProcedureCall set_launch_lan_difference_call_template();

    static ::krpc::schema::ProcedureCall launch_mode_call_template();

    static ::krpc::schema::ProcedureCall launch_phase_angle_call_template();

    static ::krpc::schema::ProcedureCall set_launch_phase_angle_call_template();

    static ::krpc::schema::ProcedureCall override_warp_to_plane_call_template();

    static ::krpc::schema::ProcedureCall set_override_warp_to_plane_call_template();

    static ::krpc::schema::ProcedureCall pvg_settings_call_template();

    static ::krpc::schema::ProcedureCall settings_call_template();

    static ::krpc::schema::ProcedureCall status_call_template();

    static ::krpc::schema::ProcedureCall warp_count_down_call_template();

    static ::krpc::schema::ProcedureCall set_warp_count_down_call_template();
  };

  /**
   * The Ascent Settings window, which holds the settings shared by the ascent paths.
   */
  class AscentSettings : public ::krpc::RemoteObject<AscentSettings> {
   public:
    AscentSettings();
    AscentSettings(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The dynamic pressure below which the angle of attack limit fades out, in pascals.
     *
     * Requires krpc::services::MechJeb::AscentSettings::limit_angle_of_attack(), and applies on the krpc::services::MechJeb::AscentType::classic
     * path.
     */
    double angle_of_attack_limit_fadeout_pressure();

    /**
     * The dynamic pressure below which the angle of attack limit fades out, in pascals.
     *
     * Requires krpc::services::MechJeb::AscentSettings::limit_angle_of_attack(), and applies on the krpc::services::MechJeb::AscentType::classic
     * path.
     */
    void set_angle_of_attack_limit_fadeout_pressure(double value);

    /**
     * Whether to deploy the antennas when the ascent finishes.
     */
    bool auto_deploy_antennas();

    /**
     * Whether to deploy the antennas when the ascent finishes.
     */
    void set_auto_deploy_antennas(bool value);

    /**
     * Whether to deploy the solar panels when the ascent finishes.
     */
    bool autodeploy_solar_panels();

    /**
     * Whether to deploy the solar panels when the ascent finishes.
     */
    void set_autodeploy_solar_panels(bool value);

    /**
     * Whether the autopilot stages when the current stage runs out of fuel.
     *
     * krpc::services::MechJeb::AscentSettings::staging() holds the staging settings.
     */
    bool autostage();

    /**
     * Whether the autopilot stages when the current stage runs out of fuel.
     *
     * krpc::services::MechJeb::AscentSettings::staging() holds the staging settings.
     */
    void set_autostage(bool value);

    /**
     * Whether to warp time during the ascent.
     *
     * The same setting as krpc::services::MechJeb::ManeuverPlanner::autowarp().
     */
    bool autowarp();

    /**
     * Whether to warp time during the ascent.
     *
     * The same setting as krpc::services::MechJeb::ManeuverPlanner::autowarp().
     */
    void set_autowarp(bool value);

    /**
     * Whether the autopilot steers by the velocity vector rather than the position vector.
     *
     * It is more accurate, though large craft may do better without it. Applies on the
     * krpc::services::MechJeb::AscentType::classic path.
     */
    bool corrective_steering();

    /**
     * Whether the autopilot steers by the velocity vector rather than the position vector.
     *
     * It is more accurate, though large craft may do better without it. Applies on the
     * krpc::services::MechJeb::AscentType::classic path.
     */
    void set_corrective_steering(bool value);

    /**
     * The gain of the corrective steering.
     *
     * Requires krpc::services::MechJeb::AscentSettings::corrective_steering(), and applies on the krpc::services::MechJeb::AscentType::classic path.
     */
    double corrective_steering_gain();

    /**
     * The gain of the corrective steering.
     *
     * Requires krpc::services::MechJeb::AscentSettings::corrective_steering(), and applies on the krpc::services::MechJeb::AscentType::classic path.
     */
    void set_corrective_steering_gain(double value);

    /**
     * The largest angle of attack the limit allows now, in degrees.
     */
    double current_max_angle_of_attack();

    /**
     * Whether the autopilot controls the roll.
     */
    bool force_roll();

    /**
     * Whether the autopilot controls the roll.
     */
    void set_force_roll(bool value);

    /**
     * Whether to limit the angle of attack.
     *
     * Applies on the krpc::services::MechJeb::AscentType::classic path.
     */
    bool limit_angle_of_attack();

    /**
     * Whether to limit the angle of attack.
     *
     * Applies on the krpc::services::MechJeb::AscentType::classic path.
     */
    void set_limit_angle_of_attack(bool value);

    /**
     * Whether the angle of attack limit is limiting the steering.
     */
    bool limiting_angle_of_attack();

    /**
     * The largest angle of attack, in degrees.
     *
     * Requires krpc::services::MechJeb::AscentSettings::limit_angle_of_attack(), and applies on the krpc::services::MechJeb::AscentType::classic
     * path.
     */
    double max_angle_of_attack();

    /**
     * The largest angle of attack, in degrees.
     *
     * Requires krpc::services::MechJeb::AscentSettings::limit_angle_of_attack(), and applies on the krpc::services::MechJeb::AscentType::classic
     * path.
     */
    void set_max_angle_of_attack(double value);

    /**
     * The altitude above which the autopilot controls the roll, in meters.
     *
     * Requires krpc::services::MechJeb::AscentSettings::force_roll().
     */
    double roll_altitude();

    /**
     * The altitude above which the autopilot controls the roll, in meters.
     *
     * Requires krpc::services::MechJeb::AscentSettings::force_roll().
     */
    void set_roll_altitude(double value);

    /**
     * Whether to skip the circularization burn.
     */
    bool skip_circularization();

    /**
     * Whether to skip the circularization burn.
     */
    void set_skip_circularization(bool value);

    /**
     * The autostaging settings. The same object as krpc::services::MechJeb::Utilities::staging().
     */
    MechJeb::Autostaging staging();

    /**
     * The throttle limiters. The same object as krpc::services::MechJeb::Utilities::thrust().
     */
    MechJeb::ThrustLimiter thrust();

    /**
     * The roll during the turn, in degrees.
     *
     * Requires krpc::services::MechJeb::AscentSettings::force_roll().
     */
    double turn_roll();

    /**
     * The roll during the turn, in degrees.
     *
     * Requires krpc::services::MechJeb::AscentSettings::force_roll().
     */
    void set_turn_roll(double value);

    /**
     * The roll during the vertical climb, in degrees.
     *
     * Requires krpc::services::MechJeb::AscentSettings::force_roll().
     */
    double vertical_roll();

    /**
     * The roll during the vertical climb, in degrees.
     *
     * Requires krpc::services::MechJeb::AscentSettings::force_roll().
     */
    void set_vertical_roll(double value);

    ::krpc::Stream<double> angle_of_attack_limit_fadeout_pressure_stream();

    ::krpc::Stream<bool> auto_deploy_antennas_stream();

    ::krpc::Stream<bool> autodeploy_solar_panels_stream();

    ::krpc::Stream<bool> autostage_stream();

    ::krpc::Stream<bool> autowarp_stream();

    ::krpc::Stream<bool> corrective_steering_stream();

    ::krpc::Stream<double> corrective_steering_gain_stream();

    ::krpc::Stream<double> current_max_angle_of_attack_stream();

    ::krpc::Stream<bool> force_roll_stream();

    ::krpc::Stream<bool> limit_angle_of_attack_stream();

    ::krpc::Stream<bool> limiting_angle_of_attack_stream();

    ::krpc::Stream<double> max_angle_of_attack_stream();

    ::krpc::Stream<double> roll_altitude_stream();

    ::krpc::Stream<bool> skip_circularization_stream();

    ::krpc::Stream<MechJeb::Autostaging> staging_stream();

    ::krpc::Stream<MechJeb::ThrustLimiter> thrust_stream();

    ::krpc::Stream<double> turn_roll_stream();

    ::krpc::Stream<double> vertical_roll_stream();

    ::krpc::schema::ProcedureCall angle_of_attack_limit_fadeout_pressure_call();

    ::krpc::schema::ProcedureCall set_angle_of_attack_limit_fadeout_pressure_call(double value);

    ::krpc::schema::ProcedureCall auto_deploy_antennas_call();

    ::krpc::schema::ProcedureCall set_auto_deploy_antennas_call(bool value);

    ::krpc::schema::ProcedureCall autodeploy_solar_panels_call();

    ::krpc::schema::ProcedureCall set_autodeploy_solar_panels_call(bool value);

    ::krpc::schema::ProcedureCall autostage_call();

    ::krpc::schema::ProcedureCall set_autostage_call(bool value);

    ::krpc::schema::ProcedureCall autowarp_call();

    ::krpc::schema::ProcedureCall set_autowarp_call(bool value);

    ::krpc::schema::ProcedureCall corrective_steering_call();

    ::krpc::schema::ProcedureCall set_corrective_steering_call(bool value);

    ::krpc::schema::ProcedureCall corrective_steering_gain_call();

    ::krpc::schema::ProcedureCall set_corrective_steering_gain_call(double value);

    ::krpc::schema::ProcedureCall current_max_angle_of_attack_call();

    ::krpc::schema::ProcedureCall force_roll_call();

    ::krpc::schema::ProcedureCall set_force_roll_call(bool value);

    ::krpc::schema::ProcedureCall limit_angle_of_attack_call();

    ::krpc::schema::ProcedureCall set_limit_angle_of_attack_call(bool value);

    ::krpc::schema::ProcedureCall limiting_angle_of_attack_call();

    ::krpc::schema::ProcedureCall max_angle_of_attack_call();

    ::krpc::schema::ProcedureCall set_max_angle_of_attack_call(double value);

    ::krpc::schema::ProcedureCall roll_altitude_call();

    ::krpc::schema::ProcedureCall set_roll_altitude_call(double value);

    ::krpc::schema::ProcedureCall skip_circularization_call();

    ::krpc::schema::ProcedureCall set_skip_circularization_call(bool value);

    ::krpc::schema::ProcedureCall staging_call();

    ::krpc::schema::ProcedureCall thrust_call();

    ::krpc::schema::ProcedureCall turn_roll_call();

    ::krpc::schema::ProcedureCall set_turn_roll_call(double value);

    ::krpc::schema::ProcedureCall vertical_roll_call();

    ::krpc::schema::ProcedureCall set_vertical_roll_call(double value);

    static ::krpc::schema::ProcedureCall angle_of_attack_limit_fadeout_pressure_call_template();

    static ::krpc::schema::ProcedureCall set_angle_of_attack_limit_fadeout_pressure_call_template();

    static ::krpc::schema::ProcedureCall auto_deploy_antennas_call_template();

    static ::krpc::schema::ProcedureCall set_auto_deploy_antennas_call_template();

    static ::krpc::schema::ProcedureCall autodeploy_solar_panels_call_template();

    static ::krpc::schema::ProcedureCall set_autodeploy_solar_panels_call_template();

    static ::krpc::schema::ProcedureCall autostage_call_template();

    static ::krpc::schema::ProcedureCall set_autostage_call_template();

    static ::krpc::schema::ProcedureCall autowarp_call_template();

    static ::krpc::schema::ProcedureCall set_autowarp_call_template();

    static ::krpc::schema::ProcedureCall corrective_steering_call_template();

    static ::krpc::schema::ProcedureCall set_corrective_steering_call_template();

    static ::krpc::schema::ProcedureCall corrective_steering_gain_call_template();

    static ::krpc::schema::ProcedureCall set_corrective_steering_gain_call_template();

    static ::krpc::schema::ProcedureCall current_max_angle_of_attack_call_template();

    static ::krpc::schema::ProcedureCall force_roll_call_template();

    static ::krpc::schema::ProcedureCall set_force_roll_call_template();

    static ::krpc::schema::ProcedureCall limit_angle_of_attack_call_template();

    static ::krpc::schema::ProcedureCall set_limit_angle_of_attack_call_template();

    static ::krpc::schema::ProcedureCall limiting_angle_of_attack_call_template();

    static ::krpc::schema::ProcedureCall max_angle_of_attack_call_template();

    static ::krpc::schema::ProcedureCall set_max_angle_of_attack_call_template();

    static ::krpc::schema::ProcedureCall roll_altitude_call_template();

    static ::krpc::schema::ProcedureCall set_roll_altitude_call_template();

    static ::krpc::schema::ProcedureCall skip_circularization_call_template();

    static ::krpc::schema::ProcedureCall set_skip_circularization_call_template();

    static ::krpc::schema::ProcedureCall staging_call_template();

    static ::krpc::schema::ProcedureCall thrust_call_template();

    static ::krpc::schema::ProcedureCall turn_roll_call_template();

    static ::krpc::schema::ProcedureCall set_turn_roll_call_template();

    static ::krpc::schema::ProcedureCall vertical_roll_call_template();

    static ::krpc::schema::ProcedureCall set_vertical_roll_call_template();
  };

  /**
   * The Attitude Adjustment window, which selects the attitude controller that the
   * autopilots steer with.
   */
  class AttitudeAdjustment : public ::krpc::RemoteObject<AttitudeAdjustment> {
   public:
    AttitudeAdjustment();
    AttitudeAdjustment(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The attitude controller.
     */
    MechJeb::AttitudeController controller();

    /**
     * The attitude controller.
     */
    void set_controller(MechJeb::AttitudeController value);

    /**
     * Whether the attitude controller turns RCS on for a large attitude error, and off once
     * the vessel settles.
     */
    bool rcs_auto();

    /**
     * Whether the attitude controller turns RCS on for a large attitude error, and off once
     * the vessel settles.
     */
    void set_rcs_auto(bool value);

    ::krpc::Stream<MechJeb::AttitudeController> controller_stream();

    ::krpc::Stream<bool> rcs_auto_stream();

    ::krpc::schema::ProcedureCall controller_call();

    ::krpc::schema::ProcedureCall set_controller_call(MechJeb::AttitudeController value);

    ::krpc::schema::ProcedureCall rcs_auto_call();

    ::krpc::schema::ProcedureCall set_rcs_auto_call(bool value);

    static ::krpc::schema::ProcedureCall controller_call_template();

    static ::krpc::schema::ProcedureCall set_controller_call_template();

    static ::krpc::schema::ProcedureCall rcs_auto_call_template();

    static ::krpc::schema::ProcedureCall set_rcs_auto_call_template();
  };

  /**
   * The autostaging settings, which the Utilities and Ascent Settings windows show.
   */
  class Autostaging : public ::krpc::RemoteObject<Autostaging> {
   public:
    Autostaging();
    Autostaging(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Enable the controller until the next staging. Throws an exception if the controller is
     * enabled.
     */
    void autostage_once();

    /**
     * The last stage the controller activates.
     */
    int32_t autostage_limit();

    /**
     * The last stage the controller activates.
     */
    void set_autostage_limit(int32_t value);

    /**
     * The delay after each staging, in seconds.
     */
    double autostage_post_delay();

    /**
     * The delay after each staging, in seconds.
     */
    void set_autostage_post_delay(double value);

    /**
     * The delay before each staging, in seconds.
     */
    double autostage_pre_delay();

    /**
     * The delay before each staging, in seconds.
     */
    void set_autostage_pre_delay(double value);

    /**
     * Whether the controller disables itself after the next staging.
     *
     * See krpc::services::MechJeb::Autostaging::autostage_once().
     */
    bool autostaging_once();

    /**
     * The fraction of full thrust at which the controller releases the launch clamps.
     */
    double clamp_auto_stage_thrust_pct();

    /**
     * The fraction of full thrust at which the controller releases the launch clamps.
     */
    void set_clamp_auto_stage_thrust_pct(double value);

    /**
     * Whether the module is enabled.
     */
    bool enabled();

    /**
     * Whether the module is enabled.
     */
    void set_enabled(bool value);

    /**
     * The largest aerothermal flux at which the controller jettisons a fairing, in
     * W/m².
     */
    double fairing_max_aerothermal_flux();

    /**
     * The largest aerothermal flux at which the controller jettisons a fairing, in
     * W/m².
     */
    void set_fairing_max_aerothermal_flux(double value);

    /**
     * The largest dynamic pressure at which the controller jettisons a fairing, in pascals.
     */
    double fairing_max_dynamic_pressure();

    /**
     * The largest dynamic pressure at which the controller jettisons a fairing, in pascals.
     */
    void set_fairing_max_dynamic_pressure(double value);

    /**
     * The lowest altitude at which the controller jettisons a fairing, in meters.
     */
    double fairing_min_altitude();

    /**
     * The lowest altitude at which the controller jettisons a fairing, in meters.
     */
    void set_fairing_min_altitude(double value);

    /**
     * Whether the controller ignites the next stage before the current one burns out.
     */
    bool hot_staging();

    /**
     * Whether the controller ignites the next stage before the current one burns out.
     */
    void set_hot_staging(bool value);

    /**
     * The time before burnout at which a hot staging happens, in seconds.
     *
     * Requires krpc::services::MechJeb::Autostaging::hot_staging().
     */
    double hot_staging_lead_time();

    /**
     * The time before burnout at which a hot staging happens, in seconds.
     *
     * Requires krpc::services::MechJeb::Autostaging::hot_staging().
     */
    void set_hot_staging_lead_time(double value);

    ::krpc::Stream<void> autostage_once_stream();

    ::krpc::Stream<int32_t> autostage_limit_stream();

    ::krpc::Stream<double> autostage_post_delay_stream();

    ::krpc::Stream<double> autostage_pre_delay_stream();

    ::krpc::Stream<bool> autostaging_once_stream();

    ::krpc::Stream<double> clamp_auto_stage_thrust_pct_stream();

    ::krpc::Stream<bool> enabled_stream();

    ::krpc::Stream<double> fairing_max_aerothermal_flux_stream();

    ::krpc::Stream<double> fairing_max_dynamic_pressure_stream();

    ::krpc::Stream<double> fairing_min_altitude_stream();

    ::krpc::Stream<bool> hot_staging_stream();

    ::krpc::Stream<double> hot_staging_lead_time_stream();

    ::krpc::schema::ProcedureCall autostage_once_call();

    ::krpc::schema::ProcedureCall autostage_limit_call();

    ::krpc::schema::ProcedureCall set_autostage_limit_call(int32_t value);

    ::krpc::schema::ProcedureCall autostage_post_delay_call();

    ::krpc::schema::ProcedureCall set_autostage_post_delay_call(double value);

    ::krpc::schema::ProcedureCall autostage_pre_delay_call();

    ::krpc::schema::ProcedureCall set_autostage_pre_delay_call(double value);

    ::krpc::schema::ProcedureCall autostaging_once_call();

    ::krpc::schema::ProcedureCall clamp_auto_stage_thrust_pct_call();

    ::krpc::schema::ProcedureCall set_clamp_auto_stage_thrust_pct_call(double value);

    ::krpc::schema::ProcedureCall enabled_call();

    ::krpc::schema::ProcedureCall set_enabled_call(bool value);

    ::krpc::schema::ProcedureCall fairing_max_aerothermal_flux_call();

    ::krpc::schema::ProcedureCall set_fairing_max_aerothermal_flux_call(double value);

    ::krpc::schema::ProcedureCall fairing_max_dynamic_pressure_call();

    ::krpc::schema::ProcedureCall set_fairing_max_dynamic_pressure_call(double value);

    ::krpc::schema::ProcedureCall fairing_min_altitude_call();

    ::krpc::schema::ProcedureCall set_fairing_min_altitude_call(double value);

    ::krpc::schema::ProcedureCall hot_staging_call();

    ::krpc::schema::ProcedureCall set_hot_staging_call(bool value);

    ::krpc::schema::ProcedureCall hot_staging_lead_time_call();

    ::krpc::schema::ProcedureCall set_hot_staging_lead_time_call(double value);

    static ::krpc::schema::ProcedureCall autostage_once_call_template();

    static ::krpc::schema::ProcedureCall autostage_limit_call_template();

    static ::krpc::schema::ProcedureCall set_autostage_limit_call_template();

    static ::krpc::schema::ProcedureCall autostage_post_delay_call_template();

    static ::krpc::schema::ProcedureCall set_autostage_post_delay_call_template();

    static ::krpc::schema::ProcedureCall autostage_pre_delay_call_template();

    static ::krpc::schema::ProcedureCall set_autostage_pre_delay_call_template();

    static ::krpc::schema::ProcedureCall autostaging_once_call_template();

    static ::krpc::schema::ProcedureCall clamp_auto_stage_thrust_pct_call_template();

    static ::krpc::schema::ProcedureCall set_clamp_auto_stage_thrust_pct_call_template();

    static ::krpc::schema::ProcedureCall enabled_call_template();

    static ::krpc::schema::ProcedureCall set_enabled_call_template();

    static ::krpc::schema::ProcedureCall fairing_max_aerothermal_flux_call_template();

    static ::krpc::schema::ProcedureCall set_fairing_max_aerothermal_flux_call_template();

    static ::krpc::schema::ProcedureCall fairing_max_dynamic_pressure_call_template();

    static ::krpc::schema::ProcedureCall set_fairing_max_dynamic_pressure_call_template();

    static ::krpc::schema::ProcedureCall fairing_min_altitude_call_template();

    static ::krpc::schema::ProcedureCall set_fairing_min_altitude_call_template();

    static ::krpc::schema::ProcedureCall hot_staging_call_template();

    static ::krpc::schema::ProcedureCall set_hot_staging_call_template();

    static ::krpc::schema::ProcedureCall hot_staging_lead_time_call_template();

    static ::krpc::schema::ProcedureCall set_hot_staging_lead_time_call_template();
  };

  /**
   * The Ascent Path Editor window, which holds the settings of the classic ascent path.
   */
  class ClassicPath : public ::krpc::RemoteObject<ClassicPath> {
   public:
    ClassicPath();
    ClassicPath(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Whether the autopilot chooses the turn altitudes and speed.
     */
    bool auto_path();

    /**
     * Whether the autopilot chooses the turn altitudes and speed.
     */
    void set_auto_path(bool value);

    /**
     * The altitude at which an automatic turn ends, in meters.
     */
    double auto_turn_end_altitude();

    /**
     * The altitude at which an automatic turn starts, as a fraction of the height of the
     * atmosphere.
     *
     * Requires krpc::services::MechJeb::ClassicPath::auto_path().
     */
    float auto_turn_percent();

    /**
     * The altitude at which an automatic turn starts, as a fraction of the height of the
     * atmosphere.
     *
     * Requires krpc::services::MechJeb::ClassicPath::auto_path().
     */
    void set_auto_turn_percent(float value);

    /**
     * The factor that sets the speed at which an automatic turn starts.
     *
     * Requires krpc::services::MechJeb::ClassicPath::auto_path().
     */
    float auto_turn_speed_factor();

    /**
     * The factor that sets the speed at which an automatic turn starts.
     *
     * Requires krpc::services::MechJeb::ClassicPath::auto_path().
     */
    void set_auto_turn_speed_factor(float value);

    /**
     * The altitude at which an automatic turn starts, in meters.
     */
    double auto_turn_start_altitude();

    /**
     * The speed at which an automatic turn starts, in m/s.
     */
    double auto_turn_start_velocity();

    /**
     * The altitude at which the turn ends, in meters.
     */
    double turn_end_altitude();

    /**
     * The altitude at which the turn ends, in meters.
     */
    void set_turn_end_altitude(double value);

    /**
     * The final flight path angle, in degrees.
     */
    double turn_end_angle();

    /**
     * The final flight path angle, in degrees.
     */
    void set_turn_end_angle(double value);

    /**
     * The steepness of the turn, between 0 and 1.
     */
    double turn_shape_exponent();

    /**
     * The steepness of the turn, between 0 and 1.
     */
    void set_turn_shape_exponent(double value);

    /**
     * The altitude at which the turn starts, in meters.
     */
    double turn_start_altitude();

    /**
     * The altitude at which the turn starts, in meters.
     */
    void set_turn_start_altitude(double value);

    /**
     * The speed at which the turn starts, in m/s.
     */
    double turn_start_velocity();

    /**
     * The speed at which the turn starts, in m/s.
     */
    void set_turn_start_velocity(double value);

    ::krpc::Stream<bool> auto_path_stream();

    ::krpc::Stream<double> auto_turn_end_altitude_stream();

    ::krpc::Stream<float> auto_turn_percent_stream();

    ::krpc::Stream<float> auto_turn_speed_factor_stream();

    ::krpc::Stream<double> auto_turn_start_altitude_stream();

    ::krpc::Stream<double> auto_turn_start_velocity_stream();

    ::krpc::Stream<double> turn_end_altitude_stream();

    ::krpc::Stream<double> turn_end_angle_stream();

    ::krpc::Stream<double> turn_shape_exponent_stream();

    ::krpc::Stream<double> turn_start_altitude_stream();

    ::krpc::Stream<double> turn_start_velocity_stream();

    ::krpc::schema::ProcedureCall auto_path_call();

    ::krpc::schema::ProcedureCall set_auto_path_call(bool value);

    ::krpc::schema::ProcedureCall auto_turn_end_altitude_call();

    ::krpc::schema::ProcedureCall auto_turn_percent_call();

    ::krpc::schema::ProcedureCall set_auto_turn_percent_call(float value);

    ::krpc::schema::ProcedureCall auto_turn_speed_factor_call();

    ::krpc::schema::ProcedureCall set_auto_turn_speed_factor_call(float value);

    ::krpc::schema::ProcedureCall auto_turn_start_altitude_call();

    ::krpc::schema::ProcedureCall auto_turn_start_velocity_call();

    ::krpc::schema::ProcedureCall turn_end_altitude_call();

    ::krpc::schema::ProcedureCall set_turn_end_altitude_call(double value);

    ::krpc::schema::ProcedureCall turn_end_angle_call();

    ::krpc::schema::ProcedureCall set_turn_end_angle_call(double value);

    ::krpc::schema::ProcedureCall turn_shape_exponent_call();

    ::krpc::schema::ProcedureCall set_turn_shape_exponent_call(double value);

    ::krpc::schema::ProcedureCall turn_start_altitude_call();

    ::krpc::schema::ProcedureCall set_turn_start_altitude_call(double value);

    ::krpc::schema::ProcedureCall turn_start_velocity_call();

    ::krpc::schema::ProcedureCall set_turn_start_velocity_call(double value);

    static ::krpc::schema::ProcedureCall auto_path_call_template();

    static ::krpc::schema::ProcedureCall set_auto_path_call_template();

    static ::krpc::schema::ProcedureCall auto_turn_end_altitude_call_template();

    static ::krpc::schema::ProcedureCall auto_turn_percent_call_template();

    static ::krpc::schema::ProcedureCall set_auto_turn_percent_call_template();

    static ::krpc::schema::ProcedureCall auto_turn_speed_factor_call_template();

    static ::krpc::schema::ProcedureCall set_auto_turn_speed_factor_call_template();

    static ::krpc::schema::ProcedureCall auto_turn_start_altitude_call_template();

    static ::krpc::schema::ProcedureCall auto_turn_start_velocity_call_template();

    static ::krpc::schema::ProcedureCall turn_end_altitude_call_template();

    static ::krpc::schema::ProcedureCall set_turn_end_altitude_call_template();

    static ::krpc::schema::ProcedureCall turn_end_angle_call_template();

    static ::krpc::schema::ProcedureCall set_turn_end_angle_call_template();

    static ::krpc::schema::ProcedureCall turn_shape_exponent_call_template();

    static ::krpc::schema::ProcedureCall set_turn_shape_exponent_call_template();

    static ::krpc::schema::ProcedureCall turn_start_altitude_call_template();

    static ::krpc::schema::ProcedureCall set_turn_start_altitude_call_template();

    static ::krpc::schema::ProcedureCall turn_start_velocity_call_template();

    static ::krpc::schema::ProcedureCall set_turn_start_velocity_call_template();
  };

  /**
   * The controller of one kind of deployable part, such as antennas or solar panels.
   */
  class DeployableController : public ::krpc::RemoteObject<DeployableController> {
   public:
    DeployableController();
    DeployableController(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Whether all the parts are retracted.
     */
    bool all_retracted();

    /**
     * Extend all the parts.
     */
    void extend_all();

    /**
     * Retract all the parts.
     */
    void retract_all();

    /**
     * Whether a MechJeb autopilot deploys the parts.
     */
    bool auto_deploy();

    /**
     * Whether a MechJeb autopilot deploys the parts.
     */
    void set_auto_deploy(bool value);

    ::krpc::Stream<bool> all_retracted_stream();

    ::krpc::Stream<void> extend_all_stream();

    ::krpc::Stream<void> retract_all_stream();

    ::krpc::Stream<bool> auto_deploy_stream();

    ::krpc::schema::ProcedureCall all_retracted_call();

    ::krpc::schema::ProcedureCall extend_all_call();

    ::krpc::schema::ProcedureCall retract_all_call();

    ::krpc::schema::ProcedureCall auto_deploy_call();

    ::krpc::schema::ProcedureCall set_auto_deploy_call(bool value);

    static ::krpc::schema::ProcedureCall all_retracted_call_template();

    static ::krpc::schema::ProcedureCall extend_all_call_template();

    static ::krpc::schema::ProcedureCall retract_all_call_template();

    static ::krpc::schema::ProcedureCall auto_deploy_call_template();

    static ::krpc::schema::ProcedureCall set_auto_deploy_call_template();
  };

  /**
   * The docking autopilot, which docks with the target docking port.
   */
  class DockingAutopilot : public ::krpc::RemoteObject<DockingAutopilot> {
   public:
    DockingAutopilot();
    DockingAutopilot(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Whether the module is enabled.
     */
    bool enabled();

    /**
     * Whether the module is enabled.
     */
    void set_enabled(bool value);

    /**
     * Whether the autopilot controls the roll.
     */
    bool force_roll();

    /**
     * Whether the autopilot controls the roll.
     */
    void set_force_roll(bool value);

    /**
     * Whether krpc::services::MechJeb::DockingAutopilot::overriden_safe_distance() replaces the computed safe distance.
     */
    bool override_safe_distance();

    /**
     * Whether krpc::services::MechJeb::DockingAutopilot::overriden_safe_distance() replaces the computed safe distance.
     */
    void set_override_safe_distance(bool value);

    /**
     * Whether krpc::services::MechJeb::DockingAutopilot::overriden_target_size() replaces the computed size of the target.
     */
    bool override_target_size();

    /**
     * Whether krpc::services::MechJeb::DockingAutopilot::overriden_target_size() replaces the computed size of the target.
     */
    void set_override_target_size(bool value);

    /**
     * The safe distance from the target, in meters.
     *
     * Requires krpc::services::MechJeb::DockingAutopilot::override_safe_distance().
     */
    double overriden_safe_distance();

    /**
     * The safe distance from the target, in meters.
     *
     * Requires krpc::services::MechJeb::DockingAutopilot::override_safe_distance().
     */
    void set_overriden_safe_distance(double value);

    /**
     * The size of the target, in meters.
     *
     * Requires krpc::services::MechJeb::DockingAutopilot::override_target_size().
     */
    double overriden_target_size();

    /**
     * The size of the target, in meters.
     *
     * Requires krpc::services::MechJeb::DockingAutopilot::override_target_size().
     */
    void set_overriden_target_size(double value);

    /**
     * The roll, in degrees.
     *
     * Requires krpc::services::MechJeb::DockingAutopilot::force_roll().
     */
    double roll();

    /**
     * The roll, in degrees.
     *
     * Requires krpc::services::MechJeb::DockingAutopilot::force_roll().
     */
    void set_roll(double value);

    /**
     * The safe distance from the target that the autopilot uses, in meters.
     */
    float safe_distance();

    /**
     * The largest speed relative to the target, in m/s.
     */
    double speed_limit();

    /**
     * The largest speed relative to the target, in m/s.
     */
    void set_speed_limit(double value);

    /**
     * The status of the autopilot.
     */
    std::string status();

    /**
     * The size of the target that the autopilot uses, in meters.
     */
    float target_size();

    ::krpc::Stream<bool> enabled_stream();

    ::krpc::Stream<bool> force_roll_stream();

    ::krpc::Stream<bool> override_safe_distance_stream();

    ::krpc::Stream<bool> override_target_size_stream();

    ::krpc::Stream<double> overriden_safe_distance_stream();

    ::krpc::Stream<double> overriden_target_size_stream();

    ::krpc::Stream<double> roll_stream();

    ::krpc::Stream<float> safe_distance_stream();

    ::krpc::Stream<double> speed_limit_stream();

    ::krpc::Stream<std::string> status_stream();

    ::krpc::Stream<float> target_size_stream();

    ::krpc::schema::ProcedureCall enabled_call();

    ::krpc::schema::ProcedureCall set_enabled_call(bool value);

    ::krpc::schema::ProcedureCall force_roll_call();

    ::krpc::schema::ProcedureCall set_force_roll_call(bool value);

    ::krpc::schema::ProcedureCall override_safe_distance_call();

    ::krpc::schema::ProcedureCall set_override_safe_distance_call(bool value);

    ::krpc::schema::ProcedureCall override_target_size_call();

    ::krpc::schema::ProcedureCall set_override_target_size_call(bool value);

    ::krpc::schema::ProcedureCall overriden_safe_distance_call();

    ::krpc::schema::ProcedureCall set_overriden_safe_distance_call(double value);

    ::krpc::schema::ProcedureCall overriden_target_size_call();

    ::krpc::schema::ProcedureCall set_overriden_target_size_call(double value);

    ::krpc::schema::ProcedureCall roll_call();

    ::krpc::schema::ProcedureCall set_roll_call(double value);

    ::krpc::schema::ProcedureCall safe_distance_call();

    ::krpc::schema::ProcedureCall speed_limit_call();

    ::krpc::schema::ProcedureCall set_speed_limit_call(double value);

    ::krpc::schema::ProcedureCall status_call();

    ::krpc::schema::ProcedureCall target_size_call();

    static ::krpc::schema::ProcedureCall enabled_call_template();

    static ::krpc::schema::ProcedureCall set_enabled_call_template();

    static ::krpc::schema::ProcedureCall force_roll_call_template();

    static ::krpc::schema::ProcedureCall set_force_roll_call_template();

    static ::krpc::schema::ProcedureCall override_safe_distance_call_template();

    static ::krpc::schema::ProcedureCall set_override_safe_distance_call_template();

    static ::krpc::schema::ProcedureCall override_target_size_call_template();

    static ::krpc::schema::ProcedureCall set_override_target_size_call_template();

    static ::krpc::schema::ProcedureCall overriden_safe_distance_call_template();

    static ::krpc::schema::ProcedureCall set_overriden_safe_distance_call_template();

    static ::krpc::schema::ProcedureCall overriden_target_size_call_template();

    static ::krpc::schema::ProcedureCall set_overriden_target_size_call_template();

    static ::krpc::schema::ProcedureCall roll_call_template();

    static ::krpc::schema::ProcedureCall set_roll_call_template();

    static ::krpc::schema::ProcedureCall safe_distance_call_template();

    static ::krpc::schema::ProcedureCall speed_limit_call_template();

    static ::krpc::schema::ProcedureCall set_speed_limit_call_template();

    static ::krpc::schema::ProcedureCall status_call_template();

    static ::krpc::schema::ProcedureCall target_size_call_template();
  };

  /**
   * The Landing Guidance window, which lands at a target or wherever the vessel comes down.
   */
  class LandingGuidance : public ::krpc::RemoteObject<LandingGuidance> {
   public:
    LandingGuidance();
    LandingGuidance(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Stop the landing.
     */
    void abort_autoland();

    /**
     * The world space position of the landing target. Throws an exception if there is no
     * landing target.
     */
    std::tuple<double, double, double> get_target_position();

    /**
     * The landing target as text.
     */
    std::string get_target_string();

    /**
     * Land at the target. See krpc::services::MechJeb::LandingGuidance::set_target().
     * Throws an exception if there is no target, or the vessel is landed or splashed down.
     */
    void land_at_target();

    /**
     * Land wherever the vessel comes down. Throws an exception if the vessel is landed or
     * splashed down.
     */
    void land_somewhere();

    /**
     * Let the player pick the landing target on the map.
     */
    void pick_target_on_map();

    /**
     * Set the landing target to a position on the surface of a body.
     * @param body The body.
     * @param latitude The latitude, in degrees.
     * @param longitude The longitude, in degrees.
     */
    void set_target(SpaceCenter::CelestialBody body, double latitude, double longitude);

    /**
     * Whether to warp time during the landing.
     *
     * The same setting as krpc::services::MechJeb::ManeuverPlanner::autowarp().
     */
    bool autowarp();

    /**
     * Whether to warp time during the landing.
     *
     * The same setting as krpc::services::MechJeb::ManeuverPlanner::autowarp().
     */
    void set_autowarp(bool value);

    /**
     * Whether the autopilot deploys the parachutes.
     */
    bool deploy_chutes();

    /**
     * Whether the autopilot deploys the parachutes.
     */
    void set_deploy_chutes(bool value);

    /**
     * Whether the autopilot deploys the landing gear.
     */
    bool deploy_gears();

    /**
     * Whether the autopilot deploys the landing gear.
     */
    void set_deploy_gears(bool value);

    /**
     * Whether the module is enabled.
     */
    bool enabled();

    /**
     * Whether the module is enabled.
     */
    void set_enabled(bool value);

    /**
     * The last stage in which the autopilot deploys the parachutes.
     */
    int32_t limit_chutes_stage();

    /**
     * The last stage in which the autopilot deploys the parachutes.
     */
    void set_limit_chutes_stage(int32_t value);

    /**
     * The last stage in which the autopilot deploys the landing gear.
     */
    int32_t limit_gears_stage();

    /**
     * The last stage in which the autopilot deploys the landing gear.
     */
    void set_limit_gears_stage(int32_t value);

    /**
     * Whether the autopilot corrects its course with RCS.
     */
    bool rcs_adjustment();

    /**
     * Whether the autopilot corrects its course with RCS.
     */
    void set_rcs_adjustment(bool value);

    /**
     * The status of the autopilot.
     */
    std::string status();

    /**
     * The speed at touchdown, in m/s.
     */
    double touchdown_speed();

    /**
     * The speed at touchdown, in m/s.
     */
    void set_touchdown_speed(double value);

    ::krpc::Stream<void> abort_autoland_stream();

    ::krpc::Stream<std::tuple<double, double, double>> get_target_position_stream();

    ::krpc::Stream<std::string> get_target_string_stream();

    ::krpc::Stream<void> land_at_target_stream();

    ::krpc::Stream<void> land_somewhere_stream();

    ::krpc::Stream<void> pick_target_on_map_stream();

    ::krpc::Stream<void> set_target_stream(SpaceCenter::CelestialBody body, double latitude, double longitude);

    ::krpc::Stream<bool> autowarp_stream();

    ::krpc::Stream<bool> deploy_chutes_stream();

    ::krpc::Stream<bool> deploy_gears_stream();

    ::krpc::Stream<bool> enabled_stream();

    ::krpc::Stream<int32_t> limit_chutes_stage_stream();

    ::krpc::Stream<int32_t> limit_gears_stage_stream();

    ::krpc::Stream<bool> rcs_adjustment_stream();

    ::krpc::Stream<std::string> status_stream();

    ::krpc::Stream<double> touchdown_speed_stream();

    ::krpc::schema::ProcedureCall abort_autoland_call();

    ::krpc::schema::ProcedureCall get_target_position_call();

    ::krpc::schema::ProcedureCall get_target_string_call();

    ::krpc::schema::ProcedureCall land_at_target_call();

    ::krpc::schema::ProcedureCall land_somewhere_call();

    ::krpc::schema::ProcedureCall pick_target_on_map_call();

    ::krpc::schema::ProcedureCall set_target_call(SpaceCenter::CelestialBody body, double latitude, double longitude);

    ::krpc::schema::ProcedureCall autowarp_call();

    ::krpc::schema::ProcedureCall set_autowarp_call(bool value);

    ::krpc::schema::ProcedureCall deploy_chutes_call();

    ::krpc::schema::ProcedureCall set_deploy_chutes_call(bool value);

    ::krpc::schema::ProcedureCall deploy_gears_call();

    ::krpc::schema::ProcedureCall set_deploy_gears_call(bool value);

    ::krpc::schema::ProcedureCall enabled_call();

    ::krpc::schema::ProcedureCall set_enabled_call(bool value);

    ::krpc::schema::ProcedureCall limit_chutes_stage_call();

    ::krpc::schema::ProcedureCall set_limit_chutes_stage_call(int32_t value);

    ::krpc::schema::ProcedureCall limit_gears_stage_call();

    ::krpc::schema::ProcedureCall set_limit_gears_stage_call(int32_t value);

    ::krpc::schema::ProcedureCall rcs_adjustment_call();

    ::krpc::schema::ProcedureCall set_rcs_adjustment_call(bool value);

    ::krpc::schema::ProcedureCall status_call();

    ::krpc::schema::ProcedureCall touchdown_speed_call();

    ::krpc::schema::ProcedureCall set_touchdown_speed_call(double value);

    static ::krpc::schema::ProcedureCall abort_autoland_call_template();

    static ::krpc::schema::ProcedureCall get_target_position_call_template();

    static ::krpc::schema::ProcedureCall get_target_string_call_template();

    static ::krpc::schema::ProcedureCall land_at_target_call_template();

    static ::krpc::schema::ProcedureCall land_somewhere_call_template();

    static ::krpc::schema::ProcedureCall pick_target_on_map_call_template();

    static ::krpc::schema::ProcedureCall set_target_call_template();

    static ::krpc::schema::ProcedureCall autowarp_call_template();

    static ::krpc::schema::ProcedureCall set_autowarp_call_template();

    static ::krpc::schema::ProcedureCall deploy_chutes_call_template();

    static ::krpc::schema::ProcedureCall set_deploy_chutes_call_template();

    static ::krpc::schema::ProcedureCall deploy_gears_call_template();

    static ::krpc::schema::ProcedureCall set_deploy_gears_call_template();

    static ::krpc::schema::ProcedureCall enabled_call_template();

    static ::krpc::schema::ProcedureCall set_enabled_call_template();

    static ::krpc::schema::ProcedureCall limit_chutes_stage_call_template();

    static ::krpc::schema::ProcedureCall set_limit_chutes_stage_call_template();

    static ::krpc::schema::ProcedureCall limit_gears_stage_call_template();

    static ::krpc::schema::ProcedureCall set_limit_gears_stage_call_template();

    static ::krpc::schema::ProcedureCall rcs_adjustment_call_template();

    static ::krpc::schema::ProcedureCall set_rcs_adjustment_call_template();

    static ::krpc::schema::ProcedureCall status_call_template();

    static ::krpc::schema::ProcedureCall touchdown_speed_call_template();

    static ::krpc::schema::ProcedureCall set_touchdown_speed_call_template();
  };

  /**
   * The Maneuver Planner window, which makes maneuver nodes for its operations, and
   * executes them.
   *
   * MechJeb shares the operations, and most of their settings, between vessels.
   */
  class ManeuverPlanner : public ::krpc::RemoteObject<ManeuverPlanner> {
   public:
    ManeuverPlanner();
    ManeuverPlanner(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Stop executing the maneuver nodes.
     */
    void abort_node_execution();

    /**
     * Execute all the maneuver nodes. Throws an exception if the vessel has no maneuver
     * node.
     */
    void execute_all_nodes();

    /**
     * Execute the next maneuver node. Throws an exception if the vessel has no maneuver
     * node.
     */
    void execute_next_node();

    /**
     * Whether to warp time to the burn.
     *
     * The same setting as krpc::services::MechJeb::AscentSettings::autowarp(),
     * krpc::services::MechJeb::LandingGuidance::autowarp() and krpc::services::MechJeb::RendezvousAutopilot::autowarp().
     */
    bool autowarp();

    /**
     * Whether to warp time to the burn.
     *
     * The same setting as krpc::services::MechJeb::AscentSettings::autowarp(),
     * krpc::services::MechJeb::LandingGuidance::autowarp() and krpc::services::MechJeb::RendezvousAutopilot::autowarp().
     */
    void set_autowarp(bool value);

    /**
     * Whether a maneuver node is being executed.
     */
    bool executing_node();

    /**
     * Whether to stop the vessel's roll before the burn.
     */
    bool kill_roll_rotation();

    /**
     * Whether to stop the vessel's roll before the burn.
     */
    void set_kill_roll_rotation(bool value);

    /**
     * The time before the burn at which time warp stops, in seconds.
     */
    double lead_time();

    /**
     * The time before the burn at which time warp stops, in seconds.
     */
    void set_lead_time(double value);

    /**
     * The operation that transfers to another planet, at the departure that needs the
     * least delta-v.
     */
    MechJeb::OperationAdvancedTransfer operation_advanced_transfer();

    /**
     * The operation that changes the apoapsis.
     */
    MechJeb::OperationApoapsis operation_apoapsis();

    /**
     * The operation that circularizes the orbit.
     */
    MechJeb::OperationCircularize operation_circularize();

    /**
     * The operation that fine tunes the closest approach to the target.
     */
    MechJeb::OperationCourseCorrection operation_course_correction();

    /**
     * The operation that changes the eccentricity.
     */
    MechJeb::OperationEccentricity operation_eccentricity();

    /**
     * The operation that changes both the periapsis and the apoapsis.
     */
    MechJeb::OperationEllipticize operation_ellipticize();

    /**
     * The operation that changes the inclination.
     */
    MechJeb::OperationInclination operation_inclination();

    /**
     * The operation that transfers to another planet.
     */
    MechJeb::OperationInterplanetaryTransfer operation_interplanetary_transfer();

    /**
     * The operation that matches velocities with the target.
     */
    MechJeb::OperationKillRelVel operation_kill_rel_vel();

    /**
     * The operation that intercepts the target at a chosen time.
     */
    MechJeb::OperationLambert operation_lambert();

    /**
     * The operation that changes the longitude of the ascending node.
     */
    MechJeb::OperationLan operation_lan();

    /**
     * The operation that changes the surface longitude of the apsis.
     */
    MechJeb::OperationLongitude operation_longitude();

    /**
     * The operation that returns from a moon.
     */
    MechJeb::OperationMoonReturn operation_moon_return();

    /**
     * The operation that changes the periapsis.
     */
    MechJeb::OperationPeriapsis operation_periapsis();

    /**
     * The operation that matches planes with the target.
     */
    MechJeb::OperationPlane operation_plane();

    /**
     * The operation that changes to a resonant orbit.
     */
    MechJeb::OperationResonantOrbit operation_resonant_orbit();

    /**
     * The operation that changes the semi-major axis.
     */
    MechJeb::OperationSemiMajor operation_semi_major();

    /**
     * The operation that transfers to the target.
     */
    MechJeb::OperationTransfer operation_transfer();

    /**
     * Whether to burn with the RCS thrusters in place of the engines.
     */
    bool rcs_only();

    /**
     * Whether to burn with the RCS thrusters in place of the engines.
     */
    void set_rcs_only(bool value);

    ::krpc::Stream<void> abort_node_execution_stream();

    ::krpc::Stream<void> execute_all_nodes_stream();

    ::krpc::Stream<void> execute_next_node_stream();

    ::krpc::Stream<bool> autowarp_stream();

    ::krpc::Stream<bool> executing_node_stream();

    ::krpc::Stream<bool> kill_roll_rotation_stream();

    ::krpc::Stream<double> lead_time_stream();

    ::krpc::Stream<MechJeb::OperationAdvancedTransfer> operation_advanced_transfer_stream();

    ::krpc::Stream<MechJeb::OperationApoapsis> operation_apoapsis_stream();

    ::krpc::Stream<MechJeb::OperationCircularize> operation_circularize_stream();

    ::krpc::Stream<MechJeb::OperationCourseCorrection> operation_course_correction_stream();

    ::krpc::Stream<MechJeb::OperationEccentricity> operation_eccentricity_stream();

    ::krpc::Stream<MechJeb::OperationEllipticize> operation_ellipticize_stream();

    ::krpc::Stream<MechJeb::OperationInclination> operation_inclination_stream();

    ::krpc::Stream<MechJeb::OperationInterplanetaryTransfer> operation_interplanetary_transfer_stream();

    ::krpc::Stream<MechJeb::OperationKillRelVel> operation_kill_rel_vel_stream();

    ::krpc::Stream<MechJeb::OperationLambert> operation_lambert_stream();

    ::krpc::Stream<MechJeb::OperationLan> operation_lan_stream();

    ::krpc::Stream<MechJeb::OperationLongitude> operation_longitude_stream();

    ::krpc::Stream<MechJeb::OperationMoonReturn> operation_moon_return_stream();

    ::krpc::Stream<MechJeb::OperationPeriapsis> operation_periapsis_stream();

    ::krpc::Stream<MechJeb::OperationPlane> operation_plane_stream();

    ::krpc::Stream<MechJeb::OperationResonantOrbit> operation_resonant_orbit_stream();

    ::krpc::Stream<MechJeb::OperationSemiMajor> operation_semi_major_stream();

    ::krpc::Stream<MechJeb::OperationTransfer> operation_transfer_stream();

    ::krpc::Stream<bool> rcs_only_stream();

    ::krpc::schema::ProcedureCall abort_node_execution_call();

    ::krpc::schema::ProcedureCall execute_all_nodes_call();

    ::krpc::schema::ProcedureCall execute_next_node_call();

    ::krpc::schema::ProcedureCall autowarp_call();

    ::krpc::schema::ProcedureCall set_autowarp_call(bool value);

    ::krpc::schema::ProcedureCall executing_node_call();

    ::krpc::schema::ProcedureCall kill_roll_rotation_call();

    ::krpc::schema::ProcedureCall set_kill_roll_rotation_call(bool value);

    ::krpc::schema::ProcedureCall lead_time_call();

    ::krpc::schema::ProcedureCall set_lead_time_call(double value);

    ::krpc::schema::ProcedureCall operation_advanced_transfer_call();

    ::krpc::schema::ProcedureCall operation_apoapsis_call();

    ::krpc::schema::ProcedureCall operation_circularize_call();

    ::krpc::schema::ProcedureCall operation_course_correction_call();

    ::krpc::schema::ProcedureCall operation_eccentricity_call();

    ::krpc::schema::ProcedureCall operation_ellipticize_call();

    ::krpc::schema::ProcedureCall operation_inclination_call();

    ::krpc::schema::ProcedureCall operation_interplanetary_transfer_call();

    ::krpc::schema::ProcedureCall operation_kill_rel_vel_call();

    ::krpc::schema::ProcedureCall operation_lambert_call();

    ::krpc::schema::ProcedureCall operation_lan_call();

    ::krpc::schema::ProcedureCall operation_longitude_call();

    ::krpc::schema::ProcedureCall operation_moon_return_call();

    ::krpc::schema::ProcedureCall operation_periapsis_call();

    ::krpc::schema::ProcedureCall operation_plane_call();

    ::krpc::schema::ProcedureCall operation_resonant_orbit_call();

    ::krpc::schema::ProcedureCall operation_semi_major_call();

    ::krpc::schema::ProcedureCall operation_transfer_call();

    ::krpc::schema::ProcedureCall rcs_only_call();

    ::krpc::schema::ProcedureCall set_rcs_only_call(bool value);

    static ::krpc::schema::ProcedureCall abort_node_execution_call_template();

    static ::krpc::schema::ProcedureCall execute_all_nodes_call_template();

    static ::krpc::schema::ProcedureCall execute_next_node_call_template();

    static ::krpc::schema::ProcedureCall autowarp_call_template();

    static ::krpc::schema::ProcedureCall set_autowarp_call_template();

    static ::krpc::schema::ProcedureCall executing_node_call_template();

    static ::krpc::schema::ProcedureCall kill_roll_rotation_call_template();

    static ::krpc::schema::ProcedureCall set_kill_roll_rotation_call_template();

    static ::krpc::schema::ProcedureCall lead_time_call_template();

    static ::krpc::schema::ProcedureCall set_lead_time_call_template();

    static ::krpc::schema::ProcedureCall operation_advanced_transfer_call_template();

    static ::krpc::schema::ProcedureCall operation_apoapsis_call_template();

    static ::krpc::schema::ProcedureCall operation_circularize_call_template();

    static ::krpc::schema::ProcedureCall operation_course_correction_call_template();

    static ::krpc::schema::ProcedureCall operation_eccentricity_call_template();

    static ::krpc::schema::ProcedureCall operation_ellipticize_call_template();

    static ::krpc::schema::ProcedureCall operation_inclination_call_template();

    static ::krpc::schema::ProcedureCall operation_interplanetary_transfer_call_template();

    static ::krpc::schema::ProcedureCall operation_kill_rel_vel_call_template();

    static ::krpc::schema::ProcedureCall operation_lambert_call_template();

    static ::krpc::schema::ProcedureCall operation_lan_call_template();

    static ::krpc::schema::ProcedureCall operation_longitude_call_template();

    static ::krpc::schema::ProcedureCall operation_moon_return_call_template();

    static ::krpc::schema::ProcedureCall operation_periapsis_call_template();

    static ::krpc::schema::ProcedureCall operation_plane_call_template();

    static ::krpc::schema::ProcedureCall operation_resonant_orbit_call_template();

    static ::krpc::schema::ProcedureCall operation_semi_major_call_template();

    static ::krpc::schema::ProcedureCall operation_transfer_call_template();

    static ::krpc::schema::ProcedureCall rcs_only_call_template();

    static ::krpc::schema::ProcedureCall set_rcs_only_call_template();
  };

  /**
   * An interplanetary transfer to the target body, at the departure that needs the least
   * delta-v before krpc::services::MechJeb::OperationAdvancedTransfer::max_arrival_time().
   *
   * MechJeb searches for the departure in the background. The first call to
   * `MakeNodes` starts the search, and throws an krpc::services::MechJeb::OperationException
   * until it finishes. See krpc::services::MechJeb::OperationAdvancedTransfer::searching().
   */
  class OperationAdvancedTransfer : public ::krpc::RemoteObject<OperationAdvancedTransfer> {
   public:
    OperationAdvancedTransfer();
    OperationAdvancedTransfer(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * Whether to plan a capture burn at the destination.
     */
    bool include_capture_burn();

    /**
     * Whether to plan a capture burn at the destination.
     */
    void set_include_capture_burn(bool value);

    /**
     * The latest arrival time, as a time from now, in seconds.
     *
     * `MakeNodes` computes a default for a new target, from the synodic period and the
     * transfer time, unless it was set while the target was selected.
     */
    double max_arrival_time();

    /**
     * The latest arrival time, as a time from now, in seconds.
     *
     * `MakeNodes` computes a default for a new target, from the synodic period and the
     * transfer time, unless it was set while the target was selected.
     */
    void set_max_arrival_time(double value);

    /**
     * The altitude of the periapsis at the destination, in meters.
     *
     * `MakeNodes` sets a default for a new target body, 10 km above its atmosphere or
     * 100 km, unless it was set while the body was the target.
     */
    double periapsis_height();

    /**
     * The altitude of the periapsis at the destination, in meters.
     *
     * `MakeNodes` sets a default for a new target body, 10 km above its atmosphere or
     * 100 km, unless it was set while the body was the target.
     */
    void set_periapsis_height(double value);

    /**
     * The progress of the search for the departure, as a percentage.
     */
    int32_t search_progress();

    /**
     * Whether MechJeb is searching for the departure.
     */
    bool searching();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<bool> include_capture_burn_stream();

    ::krpc::Stream<double> max_arrival_time_stream();

    ::krpc::Stream<double> periapsis_height_stream();

    ::krpc::Stream<int32_t> search_progress_stream();

    ::krpc::Stream<bool> searching_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall include_capture_burn_call();

    ::krpc::schema::ProcedureCall set_include_capture_burn_call(bool value);

    ::krpc::schema::ProcedureCall max_arrival_time_call();

    ::krpc::schema::ProcedureCall set_max_arrival_time_call(double value);

    ::krpc::schema::ProcedureCall periapsis_height_call();

    ::krpc::schema::ProcedureCall set_periapsis_height_call(double value);

    ::krpc::schema::ProcedureCall search_progress_call();

    ::krpc::schema::ProcedureCall searching_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall include_capture_burn_call_template();

    static ::krpc::schema::ProcedureCall set_include_capture_burn_call_template();

    static ::krpc::schema::ProcedureCall max_arrival_time_call_template();

    static ::krpc::schema::ProcedureCall set_max_arrival_time_call_template();

    static ::krpc::schema::ProcedureCall periapsis_height_call_template();

    static ::krpc::schema::ProcedureCall set_periapsis_height_call_template();

    static ::krpc::schema::ProcedureCall search_progress_call_template();

    static ::krpc::schema::ProcedureCall searching_call_template();
  };

  /**
   * Change the apoapsis.
   */
  class OperationApoapsis : public ::krpc::RemoteObject<OperationApoapsis> {
   public:
    OperationApoapsis();
    OperationApoapsis(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The new apoapsis altitude, in meters.
     */
    double new_apoapsis();

    /**
     * The new apoapsis altitude, in meters.
     */
    void set_new_apoapsis(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> new_apoapsis_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall new_apoapsis_call();

    ::krpc::schema::ProcedureCall set_new_apoapsis_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall new_apoapsis_call_template();

    static ::krpc::schema::ProcedureCall set_new_apoapsis_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Circularize the orbit.
   *
   * To raise the periapsis to the apoapsis, set the time to krpc::services::MechJeb::TimeReference::apoapsis, and to lower the apoapsis to the periapsis, set it to krpc::services::MechJeb::TimeReference::periapsis. These are the cheapest.
   */
  class OperationCircularize : public ::krpc::RemoteObject<OperationCircularize> {
   public:
    OperationCircularize();
    OperationCircularize(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Fine tune the closest approach to the target.
   */
  class OperationCourseCorrection : public ::krpc::RemoteObject<OperationCourseCorrection> {
   public:
    OperationCourseCorrection();
    OperationCourseCorrection(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The periapsis altitude at a target body, in meters.
     */
    double final_periapsis_altitude();

    /**
     * The periapsis altitude at a target body, in meters.
     */
    void set_final_periapsis_altitude(double value);

    /**
     * The closest approach distance to a target vessel, in meters.
     */
    double intercept_distance();

    /**
     * The closest approach distance to a target vessel, in meters.
     */
    void set_intercept_distance(double value);

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> final_periapsis_altitude_stream();

    ::krpc::Stream<double> intercept_distance_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall final_periapsis_altitude_call();

    ::krpc::schema::ProcedureCall set_final_periapsis_altitude_call(double value);

    ::krpc::schema::ProcedureCall intercept_distance_call();

    ::krpc::schema::ProcedureCall set_intercept_distance_call(double value);

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall final_periapsis_altitude_call_template();

    static ::krpc::schema::ProcedureCall set_final_periapsis_altitude_call_template();

    static ::krpc::schema::ProcedureCall intercept_distance_call_template();

    static ::krpc::schema::ProcedureCall set_intercept_distance_call_template();
  };

  /**
   * Change the eccentricity.
   */
  class OperationEccentricity : public ::krpc::RemoteObject<OperationEccentricity> {
   public:
    OperationEccentricity();
    OperationEccentricity(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The new eccentricity.
     */
    double new_eccentricity();

    /**
     * The new eccentricity.
     */
    void set_new_eccentricity(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> new_eccentricity_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall new_eccentricity_call();

    ::krpc::schema::ProcedureCall set_new_eccentricity_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall new_eccentricity_call_template();

    static ::krpc::schema::ProcedureCall set_new_eccentricity_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Change both the periapsis and the apoapsis.
   */
  class OperationEllipticize : public ::krpc::RemoteObject<OperationEllipticize> {
   public:
    OperationEllipticize();
    OperationEllipticize(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The new apoapsis altitude, in meters.
     */
    double new_apoapsis();

    /**
     * The new apoapsis altitude, in meters.
     */
    void set_new_apoapsis(double value);

    /**
     * The new periapsis altitude, in meters.
     */
    double new_periapsis();

    /**
     * The new periapsis altitude, in meters.
     */
    void set_new_periapsis(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> new_apoapsis_stream();

    ::krpc::Stream<double> new_periapsis_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall new_apoapsis_call();

    ::krpc::schema::ProcedureCall set_new_apoapsis_call(double value);

    ::krpc::schema::ProcedureCall new_periapsis_call();

    ::krpc::schema::ProcedureCall set_new_periapsis_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall new_apoapsis_call_template();

    static ::krpc::schema::ProcedureCall set_new_apoapsis_call_template();

    static ::krpc::schema::ProcedureCall new_periapsis_call_template();

    static ::krpc::schema::ProcedureCall set_new_periapsis_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Change the inclination.
   */
  class OperationInclination : public ::krpc::RemoteObject<OperationInclination> {
   public:
    OperationInclination();
    OperationInclination(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The new inclination, in degrees.
     */
    double new_inclination();

    /**
     * The new inclination, in degrees.
     */
    void set_new_inclination(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> new_inclination_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall new_inclination_call();

    ::krpc::schema::ProcedureCall set_new_inclination_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall new_inclination_call_template();

    static ::krpc::schema::ProcedureCall set_new_inclination_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Transfer to another planet.
   */
  class OperationInterplanetaryTransfer : public ::krpc::RemoteObject<OperationInterplanetaryTransfer> {
   public:
    OperationInterplanetaryTransfer();
    OperationInterplanetaryTransfer(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * Whether to wait for the optimal phase angle. Otherwise the transfer happens now.
     */
    bool wait_for_phase_angle();

    /**
     * Whether to wait for the optimal phase angle. Otherwise the transfer happens now.
     */
    void set_wait_for_phase_angle(bool value);

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<bool> wait_for_phase_angle_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall wait_for_phase_angle_call();

    ::krpc::schema::ProcedureCall set_wait_for_phase_angle_call(bool value);

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall wait_for_phase_angle_call_template();

    static ::krpc::schema::ProcedureCall set_wait_for_phase_angle_call_template();
  };

  /**
   * Match velocities with the target.
   */
  class OperationKillRelVel : public ::krpc::RemoteObject<OperationKillRelVel> {
   public:
    OperationKillRelVel();
    OperationKillRelVel(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Intercept the target at a chosen time.
   */
  class OperationLambert : public ::krpc::RemoteObject<OperationLambert> {
   public:
    OperationLambert();
    OperationLambert(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The time from the maneuver to the intercept, in seconds.
     */
    double intercept_interval();

    /**
     * The time from the maneuver to the intercept, in seconds.
     */
    void set_intercept_interval(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> intercept_interval_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall intercept_interval_call();

    ::krpc::schema::ProcedureCall set_intercept_interval_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall intercept_interval_call_template();

    static ::krpc::schema::ProcedureCall set_intercept_interval_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Change the longitude of the ascending node.
   */
  class OperationLan : public ::krpc::RemoteObject<OperationLan> {
   public:
    OperationLan();
    OperationLan(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The new longitude of the ascending node, in degrees.
     *
     * MechJeb holds this value in the target controller of each vessel, as the longitude of
     * the position target. Setting it also moves the position target.
     */
    double new_lan();

    /**
     * The new longitude of the ascending node, in degrees.
     *
     * MechJeb holds this value in the target controller of each vessel, as the longitude of
     * the position target. Setting it also moves the position target.
     */
    void set_new_lan(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> new_lan_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall new_lan_call();

    ::krpc::schema::ProcedureCall set_new_lan_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall new_lan_call_template();

    static ::krpc::schema::ProcedureCall set_new_lan_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Change the surface longitude of the apsis.
   */
  class OperationLongitude : public ::krpc::RemoteObject<OperationLongitude> {
   public:
    OperationLongitude();
    OperationLongitude(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The new surface longitude of the apsis after one orbit, in degrees.
     *
     * MechJeb holds this value in the target controller of each vessel, as the longitude of
     * the position target. Setting it also moves the position target.
     */
    double new_surface_longitude();

    /**
     * The new surface longitude of the apsis after one orbit, in degrees.
     *
     * MechJeb holds this value in the target controller of each vessel, as the longitude of
     * the position target. Setting it also moves the position target.
     */
    void set_new_surface_longitude(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> new_surface_longitude_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall new_surface_longitude_call();

    ::krpc::schema::ProcedureCall set_new_surface_longitude_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall new_surface_longitude_call_template();

    static ::krpc::schema::ProcedureCall set_new_surface_longitude_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Return from a moon to the body it orbits.
   */
  class OperationMoonReturn : public ::krpc::RemoteObject<OperationMoonReturn> {
   public:
    OperationMoonReturn();
    OperationMoonReturn(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The approximate periapsis altitude at the body, in meters.
     */
    double moon_return_altitude();

    /**
     * The approximate periapsis altitude at the body, in meters.
     */
    void set_moon_return_altitude(double value);

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> moon_return_altitude_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall moon_return_altitude_call();

    ::krpc::schema::ProcedureCall set_moon_return_altitude_call(double value);

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall moon_return_altitude_call_template();

    static ::krpc::schema::ProcedureCall set_moon_return_altitude_call_template();
  };

  /**
   * Change the periapsis.
   */
  class OperationPeriapsis : public ::krpc::RemoteObject<OperationPeriapsis> {
   public:
    OperationPeriapsis();
    OperationPeriapsis(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The new periapsis altitude, in meters.
     */
    double new_periapsis();

    /**
     * The new periapsis altitude, in meters.
     */
    void set_new_periapsis(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> new_periapsis_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall new_periapsis_call();

    ::krpc::schema::ProcedureCall set_new_periapsis_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall new_periapsis_call_template();

    static ::krpc::schema::ProcedureCall set_new_periapsis_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Match planes with the target.
   */
  class OperationPlane : public ::krpc::RemoteObject<OperationPlane> {
   public:
    OperationPlane();
    OperationPlane(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Change to a resonant orbit, to place satellites in a constellation.
   *
   * Start from an orbit in the plane of the constellation. To deploy satellites, set the
   * denominator to their number. A numerator one less than the denominator is the cheapest,
   * though not the fastest. The two numbers must have no common factor.
   */
  class OperationResonantOrbit : public ::krpc::RemoteObject<OperationResonantOrbit> {
   public:
    OperationResonantOrbit();
    OperationResonantOrbit(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The denominator of the ratio of the new orbital period to the current one.
     */
    int32_t resonance_denominator();

    /**
     * The denominator of the ratio of the new orbital period to the current one.
     */
    void set_resonance_denominator(int32_t value);

    /**
     * The numerator of the ratio of the new orbital period to the current one.
     */
    int32_t resonance_numerator();

    /**
     * The numerator of the ratio of the new orbital period to the current one.
     */
    void set_resonance_numerator(int32_t value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<int32_t> resonance_denominator_stream();

    ::krpc::Stream<int32_t> resonance_numerator_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall resonance_denominator_call();

    ::krpc::schema::ProcedureCall set_resonance_denominator_call(int32_t value);

    ::krpc::schema::ProcedureCall resonance_numerator_call();

    ::krpc::schema::ProcedureCall set_resonance_numerator_call(int32_t value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall resonance_denominator_call_template();

    static ::krpc::schema::ProcedureCall set_resonance_denominator_call_template();

    static ::krpc::schema::ProcedureCall resonance_numerator_call_template();

    static ::krpc::schema::ProcedureCall set_resonance_numerator_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * Change the semi-major axis.
   */
  class OperationSemiMajor : public ::krpc::RemoteObject<OperationSemiMajor> {
   public:
    OperationSemiMajor();
    OperationSemiMajor(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The new semi-major axis, in meters.
     */
    double new_semi_major_axis();

    /**
     * The new semi-major axis, in meters.
     */
    void set_new_semi_major_axis(double value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> new_semi_major_axis_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall new_semi_major_axis_call();

    ::krpc::schema::ProcedureCall set_new_semi_major_axis_call(double value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall new_semi_major_axis_call_template();

    static ::krpc::schema::ProcedureCall set_new_semi_major_axis_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * A bi-impulsive (Hohmann) transfer to the target, within one sphere of influence. It
   * suits a rendezvous with a vessel or a transfer to a moon.
   *
   * Despite the name, the transfer is often uni-impulsive. It happens at the selected time,
   * or at the optimum time.
   */
  class OperationTransfer : public ::krpc::RemoteObject<OperationTransfer> {
   public:
    OperationTransfer();
    OperationTransfer(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Make the maneuver nodes of the operation. Throws an krpc::services::MechJeb::OperationException
     * if the operation cannot make them.
     * @return The maneuver nodes.
     *
     * The nodes follow the vessel's last maneuver node, if it has one. A warning may be
     * left in `ErrorMessage`.
     */
    std::vector<SpaceCenter::Node> make_nodes();

    /**
     * Whether the transfer ends in the target's orbit. Without capture, it is an impact or
     * a flyby.
     */
    bool capture();

    /**
     * Whether the transfer ends in the target's orbit. Without capture, it is an impact or
     * a flyby.
     */
    void set_capture(bool value);

    /**
     * Whether the transfer stays in the vessel's orbital plane.
     */
    bool coplanar();

    /**
     * Whether the transfer stays in the vessel's orbital plane.
     */
    void set_coplanar(bool value);

    /**
     * The warning or error from the last call to `MakeNodes`, or an empty string.
     */
    std::string error_message();

    /**
     * The time by which the vessel arrives behind the target, in seconds.
     *
     * Requires krpc::services::MechJeb::OperationTransfer::rendezvous().
     */
    double lag_time();

    /**
     * The time by which the vessel arrives behind the target, in seconds.
     *
     * Requires krpc::services::MechJeb::OperationTransfer::rendezvous().
     */
    void set_lag_time(double value);

    /**
     * Whether to make a second node for the capture burn.
     *
     * Requires krpc::services::MechJeb::OperationTransfer::capture().
     */
    bool plan_capture();

    /**
     * Whether to make a second node for the capture burn.
     *
     * Requires krpc::services::MechJeb::OperationTransfer::capture().
     */
    void set_plan_capture(bool value);

    /**
     * Whether to meet the target, rather than reach its orbit.
     */
    bool rendezvous();

    /**
     * Whether to meet the target, rather than reach its orbit.
     */
    void set_rendezvous(bool value);

    /**
     * The time of the maneuver.
     */
    MechJeb::TimeSelector time_selector();

    ::krpc::Stream<std::vector<SpaceCenter::Node>> make_nodes_stream();

    ::krpc::Stream<bool> capture_stream();

    ::krpc::Stream<bool> coplanar_stream();

    ::krpc::Stream<std::string> error_message_stream();

    ::krpc::Stream<double> lag_time_stream();

    ::krpc::Stream<bool> plan_capture_stream();

    ::krpc::Stream<bool> rendezvous_stream();

    ::krpc::Stream<MechJeb::TimeSelector> time_selector_stream();

    ::krpc::schema::ProcedureCall make_nodes_call();

    ::krpc::schema::ProcedureCall capture_call();

    ::krpc::schema::ProcedureCall set_capture_call(bool value);

    ::krpc::schema::ProcedureCall coplanar_call();

    ::krpc::schema::ProcedureCall set_coplanar_call(bool value);

    ::krpc::schema::ProcedureCall error_message_call();

    ::krpc::schema::ProcedureCall lag_time_call();

    ::krpc::schema::ProcedureCall set_lag_time_call(double value);

    ::krpc::schema::ProcedureCall plan_capture_call();

    ::krpc::schema::ProcedureCall set_plan_capture_call(bool value);

    ::krpc::schema::ProcedureCall rendezvous_call();

    ::krpc::schema::ProcedureCall set_rendezvous_call(bool value);

    ::krpc::schema::ProcedureCall time_selector_call();

    static ::krpc::schema::ProcedureCall make_nodes_call_template();

    static ::krpc::schema::ProcedureCall capture_call_template();

    static ::krpc::schema::ProcedureCall set_capture_call_template();

    static ::krpc::schema::ProcedureCall coplanar_call_template();

    static ::krpc::schema::ProcedureCall set_coplanar_call_template();

    static ::krpc::schema::ProcedureCall error_message_call_template();

    static ::krpc::schema::ProcedureCall lag_time_call_template();

    static ::krpc::schema::ProcedureCall set_lag_time_call_template();

    static ::krpc::schema::ProcedureCall plan_capture_call_template();

    static ::krpc::schema::ProcedureCall set_plan_capture_call_template();

    static ::krpc::schema::ProcedureCall rendezvous_call_template();

    static ::krpc::schema::ProcedureCall set_rendezvous_call_template();

    static ::krpc::schema::ProcedureCall time_selector_call_template();
  };

  /**
   * The PVG Settings window, which holds the settings of the Primer Vector Guidance ascent path.
   */
  class PVGSettings : public ::krpc::RemoteObject<PVGSettings> {
   public:
    PVGSettings();
    PVGSettings(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Whether the coast comes before krpc::services::MechJeb::PVGSettings::coast_stage(), rather than after it.
     *
     * Requires krpc::services::MechJeb::PVGSettings::coast_stage_flag().
     */
    bool coast_before_flag();

    /**
     * Whether the coast comes before krpc::services::MechJeb::PVGSettings::coast_stage(), rather than after it.
     *
     * Requires krpc::services::MechJeb::PVGSettings::coast_stage_flag().
     */
    void set_coast_before_flag(bool value);

    /**
     * The stage before or after which guidance coasts.
     *
     * Requires krpc::services::MechJeb::PVGSettings::coast_stage_flag().
     */
    int32_t coast_stage();

    /**
     * The stage before or after which guidance coasts.
     *
     * Requires krpc::services::MechJeb::PVGSettings::coast_stage_flag().
     */
    void set_coast_stage(int32_t value);

    /**
     * Whether guidance coasts in krpc::services::MechJeb::PVGSettings::coast_stage().
     */
    bool coast_stage_flag();

    /**
     * Whether guidance coasts in krpc::services::MechJeb::PVGSettings::coast_stage().
     */
    void set_coast_stage_flag(bool value);

    /**
     * The dynamic pressure below which guidance starts, in pascals.
     */
    double dynamic_pressure_trigger();

    /**
     * The dynamic pressure below which guidance starts, in pascals.
     */
    void set_dynamic_pressure_trigger(double value);

    /**
     * Whether the coast has a fixed length.
     *
     * Requires krpc::services::MechJeb::PVGSettings::coast_stage_flag().
     */
    bool fixed_coast();

    /**
     * Whether the coast has a fixed length.
     *
     * Requires krpc::services::MechJeb::PVGSettings::coast_stage_flag().
     */
    void set_fixed_coast(bool value);

    /**
     * The length of the coast, in seconds.
     *
     * Requires krpc::services::MechJeb::PVGSettings::fixed_coast().
     */
    double fixed_coast_length();

    /**
     * The length of the coast, in seconds.
     *
     * Requires krpc::services::MechJeb::PVGSettings::fixed_coast().
     */
    void set_fixed_coast_length(double value);

    /**
     * The last stage that guidance plans with.
     */
    int32_t last_stage();

    /**
     * The last stage that guidance plans with.
     */
    void set_last_stage(int32_t value);

    /**
     * The limit on dynamic pressure times angle of attack, in Pa·rad.
     *
     * MechJeb clamps it to between 0 and 10000.
     */
    double limit_qa();

    /**
     * The limit on dynamic pressure times angle of attack, in Pa·rad.
     *
     * MechJeb clamps it to between 0 and 10000.
     */
    void set_limit_qa(double value);

    /**
     * The smallest delta-v of a stage that guidance plans with, in m/s.
     */
    double min_delta_v();

    /**
     * The smallest delta-v of a stage that guidance plans with, in m/s.
     */
    void set_min_delta_v(double value);

    /**
     * The stage that guidance may shut off early.
     *
     * Requires krpc::services::MechJeb::PVGSettings::optimize_stage_flag(). -1 is no stage.
     */
    int32_t optimize_stage();

    /**
     * The stage that guidance may shut off early.
     *
     * Requires krpc::services::MechJeb::PVGSettings::optimize_stage_flag(). -1 is no stage.
     */
    void set_optimize_stage(int32_t value);

    /**
     * Whether guidance may shut off krpc::services::MechJeb::PVGSettings::optimize_stage() early.
     */
    bool optimize_stage_flag();

    /**
     * Whether guidance may shut off krpc::services::MechJeb::PVGSettings::optimize_stage() early.
     */
    void set_optimize_stage_flag(bool value);

    /**
     * The pitch rate of the booster, in deg/s.
     */
    double pitch_rate();

    /**
     * The pitch rate of the booster, in deg/s.
     */
    void set_pitch_rate(double value);

    /**
     * The speed at which the booster starts to pitch over, in m/s.
     */
    double pitch_start_velocity();

    /**
     * The speed at which the booster starts to pitch over, in m/s.
     */
    void set_pitch_start_velocity(double value);

    /**
     * The angular velocity of the spin-up, in rad/s.
     *
     * Requires krpc::services::MechJeb::PVGSettings::spinup_stage_flag(). MechJeb's window shows it in revolutions per
     * minute.
     */
    double spinup_angular_velocity();

    /**
     * The angular velocity of the spin-up, in rad/s.
     *
     * Requires krpc::services::MechJeb::PVGSettings::spinup_stage_flag(). MechJeb's window shows it in revolutions per
     * minute.
     */
    void set_spinup_angular_velocity(double value);

    /**
     * The time before staging at which the spin-up starts, in seconds.
     *
     * Requires krpc::services::MechJeb::PVGSettings::spinup_stage_flag().
     */
    double spinup_lead_time();

    /**
     * The time before staging at which the spin-up starts, in seconds.
     *
     * Requires krpc::services::MechJeb::PVGSettings::spinup_stage_flag().
     */
    void set_spinup_lead_time(double value);

    /**
     * The stage before which to spin up the vessel.
     *
     * Requires krpc::services::MechJeb::PVGSettings::spinup_stage_flag().
     */
    int32_t spinup_stage();

    /**
     * The stage before which to spin up the vessel.
     *
     * Requires krpc::services::MechJeb::PVGSettings::spinup_stage_flag().
     */
    void set_spinup_stage(int32_t value);

    /**
     * Whether to spin up the vessel before krpc::services::MechJeb::PVGSettings::spinup_stage().
     */
    bool spinup_stage_flag();

    /**
     * Whether to spin up the vessel before krpc::services::MechJeb::PVGSettings::spinup_stage().
     */
    void set_spinup_stage_flag(bool value);

    /**
     * The stage after which guidance starts.
     *
     * Requires krpc::services::MechJeb::PVGSettings::staging_trigger_flag().
     */
    int32_t staging_trigger();

    /**
     * The stage after which guidance starts.
     *
     * Requires krpc::services::MechJeb::PVGSettings::staging_trigger_flag().
     */
    void set_staging_trigger(int32_t value);

    /**
     * Whether guidance starts after krpc::services::MechJeb::PVGSettings::staging_trigger().
     */
    bool staging_trigger_flag();

    /**
     * Whether guidance starts after krpc::services::MechJeb::PVGSettings::staging_trigger().
     */
    void set_staging_trigger_flag(bool value);

    /**
     * The time before an ignition at which RCS settles the propellant, in seconds.
     */
    double ullage_lead_time();

    /**
     * The time before an ignition at which RCS settles the propellant, in seconds.
     */
    void set_ullage_lead_time(double value);

    /**
     * The stages that guidance leaves unguided.
     *
     * Requires krpc::services::MechJeb::PVGSettings::unguided_stages_flag().
     */
    std::vector<int32_t> unguided_stages();

    /**
     * The stages that guidance leaves unguided.
     *
     * Requires krpc::services::MechJeb::PVGSettings::unguided_stages_flag().
     */
    void set_unguided_stages(std::vector<int32_t> value);

    /**
     * Whether guidance leaves krpc::services::MechJeb::PVGSettings::unguided_stages() unguided.
     */
    bool unguided_stages_flag();

    /**
     * Whether guidance leaves krpc::services::MechJeb::PVGSettings::unguided_stages() unguided.
     */
    void set_unguided_stages_flag(bool value);

    ::krpc::Stream<bool> coast_before_flag_stream();

    ::krpc::Stream<int32_t> coast_stage_stream();

    ::krpc::Stream<bool> coast_stage_flag_stream();

    ::krpc::Stream<double> dynamic_pressure_trigger_stream();

    ::krpc::Stream<bool> fixed_coast_stream();

    ::krpc::Stream<double> fixed_coast_length_stream();

    ::krpc::Stream<int32_t> last_stage_stream();

    ::krpc::Stream<double> limit_qa_stream();

    ::krpc::Stream<double> min_delta_v_stream();

    ::krpc::Stream<int32_t> optimize_stage_stream();

    ::krpc::Stream<bool> optimize_stage_flag_stream();

    ::krpc::Stream<double> pitch_rate_stream();

    ::krpc::Stream<double> pitch_start_velocity_stream();

    ::krpc::Stream<double> spinup_angular_velocity_stream();

    ::krpc::Stream<double> spinup_lead_time_stream();

    ::krpc::Stream<int32_t> spinup_stage_stream();

    ::krpc::Stream<bool> spinup_stage_flag_stream();

    ::krpc::Stream<int32_t> staging_trigger_stream();

    ::krpc::Stream<bool> staging_trigger_flag_stream();

    ::krpc::Stream<double> ullage_lead_time_stream();

    ::krpc::Stream<std::vector<int32_t>> unguided_stages_stream();

    ::krpc::Stream<bool> unguided_stages_flag_stream();

    ::krpc::schema::ProcedureCall coast_before_flag_call();

    ::krpc::schema::ProcedureCall set_coast_before_flag_call(bool value);

    ::krpc::schema::ProcedureCall coast_stage_call();

    ::krpc::schema::ProcedureCall set_coast_stage_call(int32_t value);

    ::krpc::schema::ProcedureCall coast_stage_flag_call();

    ::krpc::schema::ProcedureCall set_coast_stage_flag_call(bool value);

    ::krpc::schema::ProcedureCall dynamic_pressure_trigger_call();

    ::krpc::schema::ProcedureCall set_dynamic_pressure_trigger_call(double value);

    ::krpc::schema::ProcedureCall fixed_coast_call();

    ::krpc::schema::ProcedureCall set_fixed_coast_call(bool value);

    ::krpc::schema::ProcedureCall fixed_coast_length_call();

    ::krpc::schema::ProcedureCall set_fixed_coast_length_call(double value);

    ::krpc::schema::ProcedureCall last_stage_call();

    ::krpc::schema::ProcedureCall set_last_stage_call(int32_t value);

    ::krpc::schema::ProcedureCall limit_qa_call();

    ::krpc::schema::ProcedureCall set_limit_qa_call(double value);

    ::krpc::schema::ProcedureCall min_delta_v_call();

    ::krpc::schema::ProcedureCall set_min_delta_v_call(double value);

    ::krpc::schema::ProcedureCall optimize_stage_call();

    ::krpc::schema::ProcedureCall set_optimize_stage_call(int32_t value);

    ::krpc::schema::ProcedureCall optimize_stage_flag_call();

    ::krpc::schema::ProcedureCall set_optimize_stage_flag_call(bool value);

    ::krpc::schema::ProcedureCall pitch_rate_call();

    ::krpc::schema::ProcedureCall set_pitch_rate_call(double value);

    ::krpc::schema::ProcedureCall pitch_start_velocity_call();

    ::krpc::schema::ProcedureCall set_pitch_start_velocity_call(double value);

    ::krpc::schema::ProcedureCall spinup_angular_velocity_call();

    ::krpc::schema::ProcedureCall set_spinup_angular_velocity_call(double value);

    ::krpc::schema::ProcedureCall spinup_lead_time_call();

    ::krpc::schema::ProcedureCall set_spinup_lead_time_call(double value);

    ::krpc::schema::ProcedureCall spinup_stage_call();

    ::krpc::schema::ProcedureCall set_spinup_stage_call(int32_t value);

    ::krpc::schema::ProcedureCall spinup_stage_flag_call();

    ::krpc::schema::ProcedureCall set_spinup_stage_flag_call(bool value);

    ::krpc::schema::ProcedureCall staging_trigger_call();

    ::krpc::schema::ProcedureCall set_staging_trigger_call(int32_t value);

    ::krpc::schema::ProcedureCall staging_trigger_flag_call();

    ::krpc::schema::ProcedureCall set_staging_trigger_flag_call(bool value);

    ::krpc::schema::ProcedureCall ullage_lead_time_call();

    ::krpc::schema::ProcedureCall set_ullage_lead_time_call(double value);

    ::krpc::schema::ProcedureCall unguided_stages_call();

    ::krpc::schema::ProcedureCall set_unguided_stages_call(std::vector<int32_t> value);

    ::krpc::schema::ProcedureCall unguided_stages_flag_call();

    ::krpc::schema::ProcedureCall set_unguided_stages_flag_call(bool value);

    static ::krpc::schema::ProcedureCall coast_before_flag_call_template();

    static ::krpc::schema::ProcedureCall set_coast_before_flag_call_template();

    static ::krpc::schema::ProcedureCall coast_stage_call_template();

    static ::krpc::schema::ProcedureCall set_coast_stage_call_template();

    static ::krpc::schema::ProcedureCall coast_stage_flag_call_template();

    static ::krpc::schema::ProcedureCall set_coast_stage_flag_call_template();

    static ::krpc::schema::ProcedureCall dynamic_pressure_trigger_call_template();

    static ::krpc::schema::ProcedureCall set_dynamic_pressure_trigger_call_template();

    static ::krpc::schema::ProcedureCall fixed_coast_call_template();

    static ::krpc::schema::ProcedureCall set_fixed_coast_call_template();

    static ::krpc::schema::ProcedureCall fixed_coast_length_call_template();

    static ::krpc::schema::ProcedureCall set_fixed_coast_length_call_template();

    static ::krpc::schema::ProcedureCall last_stage_call_template();

    static ::krpc::schema::ProcedureCall set_last_stage_call_template();

    static ::krpc::schema::ProcedureCall limit_qa_call_template();

    static ::krpc::schema::ProcedureCall set_limit_qa_call_template();

    static ::krpc::schema::ProcedureCall min_delta_v_call_template();

    static ::krpc::schema::ProcedureCall set_min_delta_v_call_template();

    static ::krpc::schema::ProcedureCall optimize_stage_call_template();

    static ::krpc::schema::ProcedureCall set_optimize_stage_call_template();

    static ::krpc::schema::ProcedureCall optimize_stage_flag_call_template();

    static ::krpc::schema::ProcedureCall set_optimize_stage_flag_call_template();

    static ::krpc::schema::ProcedureCall pitch_rate_call_template();

    static ::krpc::schema::ProcedureCall set_pitch_rate_call_template();

    static ::krpc::schema::ProcedureCall pitch_start_velocity_call_template();

    static ::krpc::schema::ProcedureCall set_pitch_start_velocity_call_template();

    static ::krpc::schema::ProcedureCall spinup_angular_velocity_call_template();

    static ::krpc::schema::ProcedureCall set_spinup_angular_velocity_call_template();

    static ::krpc::schema::ProcedureCall spinup_lead_time_call_template();

    static ::krpc::schema::ProcedureCall set_spinup_lead_time_call_template();

    static ::krpc::schema::ProcedureCall spinup_stage_call_template();

    static ::krpc::schema::ProcedureCall set_spinup_stage_call_template();

    static ::krpc::schema::ProcedureCall spinup_stage_flag_call_template();

    static ::krpc::schema::ProcedureCall set_spinup_stage_flag_call_template();

    static ::krpc::schema::ProcedureCall staging_trigger_call_template();

    static ::krpc::schema::ProcedureCall set_staging_trigger_call_template();

    static ::krpc::schema::ProcedureCall staging_trigger_flag_call_template();

    static ::krpc::schema::ProcedureCall set_staging_trigger_flag_call_template();

    static ::krpc::schema::ProcedureCall ullage_lead_time_call_template();

    static ::krpc::schema::ProcedureCall set_ullage_lead_time_call_template();

    static ::krpc::schema::ProcedureCall unguided_stages_call_template();

    static ::krpc::schema::ProcedureCall set_unguided_stages_call_template();

    static ::krpc::schema::ProcedureCall unguided_stages_flag_call_template();

    static ::krpc::schema::ProcedureCall set_unguided_stages_flag_call_template();
  };

  /**
   * The rendezvous autopilot, which brings the vessel close to the target vessel.
   */
  class RendezvousAutopilot : public ::krpc::RemoteObject<RendezvousAutopilot> {
   public:
    RendezvousAutopilot();
    RendezvousAutopilot(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Whether to warp time during the rendezvous.
     *
     * The same setting as krpc::services::MechJeb::ManeuverPlanner::autowarp().
     */
    bool autowarp();

    /**
     * Whether to warp time during the rendezvous.
     *
     * The same setting as krpc::services::MechJeb::ManeuverPlanner::autowarp().
     */
    void set_autowarp(bool value);

    /**
     * The final distance from the target, in meters.
     */
    double desired_distance();

    /**
     * The final distance from the target, in meters.
     */
    void set_desired_distance(double value);

    /**
     * Whether the module is enabled.
     */
    bool enabled();

    /**
     * Whether the module is enabled.
     */
    void set_enabled(bool value);

    /**
     * The largest speed at which to approach the target, in m/s.
     */
    double max_closing_speed();

    /**
     * The largest speed at which to approach the target, in m/s.
     */
    void set_max_closing_speed(double value);

    /**
     * The largest number of orbits to wait for the phase angle.
     */
    double max_phasing_orbits();

    /**
     * The largest number of orbits to wait for the phase angle.
     */
    void set_max_phasing_orbits(double value);

    /**
     * The status of the autopilot.
     */
    std::string status();

    ::krpc::Stream<bool> autowarp_stream();

    ::krpc::Stream<double> desired_distance_stream();

    ::krpc::Stream<bool> enabled_stream();

    ::krpc::Stream<double> max_closing_speed_stream();

    ::krpc::Stream<double> max_phasing_orbits_stream();

    ::krpc::Stream<std::string> status_stream();

    ::krpc::schema::ProcedureCall autowarp_call();

    ::krpc::schema::ProcedureCall set_autowarp_call(bool value);

    ::krpc::schema::ProcedureCall desired_distance_call();

    ::krpc::schema::ProcedureCall set_desired_distance_call(double value);

    ::krpc::schema::ProcedureCall enabled_call();

    ::krpc::schema::ProcedureCall set_enabled_call(bool value);

    ::krpc::schema::ProcedureCall max_closing_speed_call();

    ::krpc::schema::ProcedureCall set_max_closing_speed_call(double value);

    ::krpc::schema::ProcedureCall max_phasing_orbits_call();

    ::krpc::schema::ProcedureCall set_max_phasing_orbits_call(double value);

    ::krpc::schema::ProcedureCall status_call();

    static ::krpc::schema::ProcedureCall autowarp_call_template();

    static ::krpc::schema::ProcedureCall set_autowarp_call_template();

    static ::krpc::schema::ProcedureCall desired_distance_call_template();

    static ::krpc::schema::ProcedureCall set_desired_distance_call_template();

    static ::krpc::schema::ProcedureCall enabled_call_template();

    static ::krpc::schema::ProcedureCall set_enabled_call_template();

    static ::krpc::schema::ProcedureCall max_closing_speed_call_template();

    static ::krpc::schema::ProcedureCall set_max_closing_speed_call_template();

    static ::krpc::schema::ProcedureCall max_phasing_orbits_call_template();

    static ::krpc::schema::ProcedureCall set_max_phasing_orbits_call_template();

    static ::krpc::schema::ProcedureCall status_call_template();
  };

  /**
   * The Rover Autopilot window, which drives a rover at a heading and speed, or along its
   * waypoints.
   */
  class RoverAutopilot : public ::krpc::RemoteObject<RoverAutopilot> {
   public:
    RoverAutopilot();
    RoverAutopilot(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Add a waypoint at the target. Throws an exception if the target is not a vessel or a
     * position on the surface.
     * @return The waypoint.
     */
    MechJeb::RoverWaypoint add_target();

    /**
     * Add a waypoint at a position on the surface of the body the vessel is at.
     * @param latitude The latitude, in degrees.
     * @param longitude The longitude, in degrees.
     * @return The waypoint.
     */
    MechJeb::RoverWaypoint add_waypoint(double latitude, double longitude);

    /**
     * Remove all the waypoints.
     */
    void clear_waypoints();

    /**
     * Drive along the waypoints. Throws an exception if there are none.
     */
    void drive();

    /**
     * Replace the waypoints with the target, and drive to it. Throws an exception if the
     * target is not a vessel or a position on the surface.
     */
    void drive_to_target();

    /**
     * Stop driving along the waypoints.
     */
    void stop();

    /**
     * Whether to brake when the crew leaves the rover.
     */
    bool brake_on_eject();

    /**
     * Whether to brake when the crew leaves the rover.
     */
    void set_brake_on_eject(bool value);

    /**
     * Whether to brake when the rover runs out of electric charge.
     */
    bool brake_on_energy_depletion();

    /**
     * Whether to brake when the rover runs out of electric charge.
     */
    void set_brake_on_energy_depletion(bool value);

    /**
     * Whether the autopilot holds krpc::services::MechJeb::RoverAutopilot::heading().
     */
    bool control_heading();

    /**
     * Whether the autopilot holds krpc::services::MechJeb::RoverAutopilot::heading().
     */
    void set_control_heading(bool value);

    /**
     * Whether the autopilot holds krpc::services::MechJeb::RoverAutopilot::speed().
     */
    bool control_speed();

    /**
     * Whether the autopilot holds krpc::services::MechJeb::RoverAutopilot::speed().
     */
    void set_control_speed(bool value);

    /**
     * The heading to hold, in degrees.
     *
     * Requires krpc::services::MechJeb::RoverAutopilot::control_heading().
     */
    double heading();

    /**
     * The heading to hold, in degrees.
     *
     * Requires krpc::services::MechJeb::RoverAutopilot::control_heading().
     */
    void set_heading(double value);

    /**
     * The difference between the vessel's heading and the heading to hold, in degrees.
     */
    double heading_error();

    /**
     * Whether to return to the first waypoint after the last one.
     */
    bool loop_waypoints();

    /**
     * Whether to return to the first waypoint after the last one.
     */
    void set_loop_waypoints(bool value);

    /**
     * The speed to hold, in m/s.
     *
     * Requires krpc::services::MechJeb::RoverAutopilot::control_speed().
     */
    double speed();

    /**
     * The speed to hold, in m/s.
     *
     * Requires krpc::services::MechJeb::RoverAutopilot::control_speed().
     */
    void set_speed(double value);

    /**
     * The difference between the vessel's speed and the speed to hold, in m/s.
     */
    double speed_error();

    /**
     * Whether the autopilot keeps the rover upright.
     */
    bool stability_control();

    /**
     * Whether the autopilot keeps the rover upright.
     */
    void set_stability_control(bool value);

    /**
     * The speed the autopilot drives at now, in m/s.
     */
    double target_speed();

    /**
     * Whether to warp time to daylight after braking for a lack of electric charge.
     *
     * Requires krpc::services::MechJeb::RoverAutopilot::brake_on_energy_depletion().
     */
    bool warp_to_daylight();

    /**
     * Whether to warp time to daylight after braking for a lack of electric charge.
     *
     * Requires krpc::services::MechJeb::RoverAutopilot::brake_on_energy_depletion().
     */
    void set_warp_to_daylight(bool value);

    /**
     * The index of the waypoint the autopilot drives to, or -1 if there is none.
     */
    int32_t waypoint_index();

    /**
     * The waypoints, in the order the rover drives to them.
     */
    std::vector<MechJeb::RoverWaypoint> waypoints();

    ::krpc::Stream<MechJeb::RoverWaypoint> add_target_stream();

    ::krpc::Stream<MechJeb::RoverWaypoint> add_waypoint_stream(double latitude, double longitude);

    ::krpc::Stream<void> clear_waypoints_stream();

    ::krpc::Stream<void> drive_stream();

    ::krpc::Stream<void> drive_to_target_stream();

    ::krpc::Stream<void> stop_stream();

    ::krpc::Stream<bool> brake_on_eject_stream();

    ::krpc::Stream<bool> brake_on_energy_depletion_stream();

    ::krpc::Stream<bool> control_heading_stream();

    ::krpc::Stream<bool> control_speed_stream();

    ::krpc::Stream<double> heading_stream();

    ::krpc::Stream<double> heading_error_stream();

    ::krpc::Stream<bool> loop_waypoints_stream();

    ::krpc::Stream<double> speed_stream();

    ::krpc::Stream<double> speed_error_stream();

    ::krpc::Stream<bool> stability_control_stream();

    ::krpc::Stream<double> target_speed_stream();

    ::krpc::Stream<bool> warp_to_daylight_stream();

    ::krpc::Stream<int32_t> waypoint_index_stream();

    ::krpc::Stream<std::vector<MechJeb::RoverWaypoint>> waypoints_stream();

    ::krpc::schema::ProcedureCall add_target_call();

    ::krpc::schema::ProcedureCall add_waypoint_call(double latitude, double longitude);

    ::krpc::schema::ProcedureCall clear_waypoints_call();

    ::krpc::schema::ProcedureCall drive_call();

    ::krpc::schema::ProcedureCall drive_to_target_call();

    ::krpc::schema::ProcedureCall stop_call();

    ::krpc::schema::ProcedureCall brake_on_eject_call();

    ::krpc::schema::ProcedureCall set_brake_on_eject_call(bool value);

    ::krpc::schema::ProcedureCall brake_on_energy_depletion_call();

    ::krpc::schema::ProcedureCall set_brake_on_energy_depletion_call(bool value);

    ::krpc::schema::ProcedureCall control_heading_call();

    ::krpc::schema::ProcedureCall set_control_heading_call(bool value);

    ::krpc::schema::ProcedureCall control_speed_call();

    ::krpc::schema::ProcedureCall set_control_speed_call(bool value);

    ::krpc::schema::ProcedureCall heading_call();

    ::krpc::schema::ProcedureCall set_heading_call(double value);

    ::krpc::schema::ProcedureCall heading_error_call();

    ::krpc::schema::ProcedureCall loop_waypoints_call();

    ::krpc::schema::ProcedureCall set_loop_waypoints_call(bool value);

    ::krpc::schema::ProcedureCall speed_call();

    ::krpc::schema::ProcedureCall set_speed_call(double value);

    ::krpc::schema::ProcedureCall speed_error_call();

    ::krpc::schema::ProcedureCall stability_control_call();

    ::krpc::schema::ProcedureCall set_stability_control_call(bool value);

    ::krpc::schema::ProcedureCall target_speed_call();

    ::krpc::schema::ProcedureCall warp_to_daylight_call();

    ::krpc::schema::ProcedureCall set_warp_to_daylight_call(bool value);

    ::krpc::schema::ProcedureCall waypoint_index_call();

    ::krpc::schema::ProcedureCall waypoints_call();

    static ::krpc::schema::ProcedureCall add_target_call_template();

    static ::krpc::schema::ProcedureCall add_waypoint_call_template();

    static ::krpc::schema::ProcedureCall clear_waypoints_call_template();

    static ::krpc::schema::ProcedureCall drive_call_template();

    static ::krpc::schema::ProcedureCall drive_to_target_call_template();

    static ::krpc::schema::ProcedureCall stop_call_template();

    static ::krpc::schema::ProcedureCall brake_on_eject_call_template();

    static ::krpc::schema::ProcedureCall set_brake_on_eject_call_template();

    static ::krpc::schema::ProcedureCall brake_on_energy_depletion_call_template();

    static ::krpc::schema::ProcedureCall set_brake_on_energy_depletion_call_template();

    static ::krpc::schema::ProcedureCall control_heading_call_template();

    static ::krpc::schema::ProcedureCall set_control_heading_call_template();

    static ::krpc::schema::ProcedureCall control_speed_call_template();

    static ::krpc::schema::ProcedureCall set_control_speed_call_template();

    static ::krpc::schema::ProcedureCall heading_call_template();

    static ::krpc::schema::ProcedureCall set_heading_call_template();

    static ::krpc::schema::ProcedureCall heading_error_call_template();

    static ::krpc::schema::ProcedureCall loop_waypoints_call_template();

    static ::krpc::schema::ProcedureCall set_loop_waypoints_call_template();

    static ::krpc::schema::ProcedureCall speed_call_template();

    static ::krpc::schema::ProcedureCall set_speed_call_template();

    static ::krpc::schema::ProcedureCall speed_error_call_template();

    static ::krpc::schema::ProcedureCall stability_control_call_template();

    static ::krpc::schema::ProcedureCall set_stability_control_call_template();

    static ::krpc::schema::ProcedureCall target_speed_call_template();

    static ::krpc::schema::ProcedureCall warp_to_daylight_call_template();

    static ::krpc::schema::ProcedureCall set_warp_to_daylight_call_template();

    static ::krpc::schema::ProcedureCall waypoint_index_call_template();

    static ::krpc::schema::ProcedureCall waypoints_call_template();
  };

  /**
   * A waypoint of the krpc::services::MechJeb::RoverAutopilot, as the Waypoints window shows it.
   *
   * The object is destroyed once the waypoints are cleared or replaced, as by
   * krpc::services::MechJeb::RoverAutopilot::clear_waypoints() and krpc::services::MechJeb::RoverAutopilot::drive_to_target().
   */
  class RoverWaypoint : public ::krpc::RemoteObject<RoverWaypoint> {
   public:
    RoverWaypoint();
    RoverWaypoint(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The latitude of the waypoint, in degrees. Throws an exception when set if the waypoint
     * is at a vessel.
     */
    double latitude();

    /**
     * The latitude of the waypoint, in degrees. Throws an exception when set if the waypoint
     * is at a vessel.
     */
    void set_latitude(double value);

    /**
     * The longitude of the waypoint, in degrees. Throws an exception when set if the waypoint
     * is at a vessel.
     */
    double longitude();

    /**
     * The longitude of the waypoint, in degrees. Throws an exception when set if the waypoint
     * is at a vessel.
     */
    void set_longitude(double value);

    /**
     * The highest speed on the way to the waypoint, in m/s, or 0 for no limit.
     */
    float max_speed();

    /**
     * The highest speed on the way to the waypoint, in m/s, or 0 for no limit.
     */
    void set_max_speed(float value);

    /**
     * The lowest speed on the way to the waypoint, in m/s, or 0 for no limit.
     */
    float min_speed();

    /**
     * The lowest speed on the way to the waypoint, in m/s, or 0 for no limit.
     */
    void set_min_speed(float value);

    /**
     * The name of the waypoint.
     */
    std::string name();

    /**
     * The name of the waypoint.
     */
    void set_name(std::string value);

    /**
     * The distance from the waypoint at which the rover has reached it, in meters.
     */
    float radius();

    /**
     * The distance from the waypoint at which the rover has reached it, in meters.
     */
    void set_radius(float value);

    ::krpc::Stream<double> latitude_stream();

    ::krpc::Stream<double> longitude_stream();

    ::krpc::Stream<float> max_speed_stream();

    ::krpc::Stream<float> min_speed_stream();

    ::krpc::Stream<std::string> name_stream();

    ::krpc::Stream<float> radius_stream();

    ::krpc::schema::ProcedureCall latitude_call();

    ::krpc::schema::ProcedureCall set_latitude_call(double value);

    ::krpc::schema::ProcedureCall longitude_call();

    ::krpc::schema::ProcedureCall set_longitude_call(double value);

    ::krpc::schema::ProcedureCall max_speed_call();

    ::krpc::schema::ProcedureCall set_max_speed_call(float value);

    ::krpc::schema::ProcedureCall min_speed_call();

    ::krpc::schema::ProcedureCall set_min_speed_call(float value);

    ::krpc::schema::ProcedureCall name_call();

    ::krpc::schema::ProcedureCall set_name_call(std::string value);

    ::krpc::schema::ProcedureCall radius_call();

    ::krpc::schema::ProcedureCall set_radius_call(float value);

    static ::krpc::schema::ProcedureCall latitude_call_template();

    static ::krpc::schema::ProcedureCall set_latitude_call_template();

    static ::krpc::schema::ProcedureCall longitude_call_template();

    static ::krpc::schema::ProcedureCall set_longitude_call_template();

    static ::krpc::schema::ProcedureCall max_speed_call_template();

    static ::krpc::schema::ProcedureCall set_max_speed_call_template();

    static ::krpc::schema::ProcedureCall min_speed_call_template();

    static ::krpc::schema::ProcedureCall set_min_speed_call_template();

    static ::krpc::schema::ProcedureCall name_call_template();

    static ::krpc::schema::ProcedureCall set_name_call_template();

    static ::krpc::schema::ProcedureCall radius_call_template();

    static ::krpc::schema::ProcedureCall set_radius_call_template();
  };

  /**
   * The Smart A.S.S. window, which points the vessel in a chosen direction.
   */
  class SmartASS : public ::krpc::RemoteObject<SmartASS> {
   public:
    SmartASS();
    SmartASS(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Apply the settings.
     * @param reset_pid Whether to reset the attitude controller. Use it only if the
     * vessel does not follow the new settings.
     */
    void update(bool reset_pid);

    /**
     * The direction in krpc::services::MechJeb::SmartASS::advanced_reference().
     *
     * Applies in the krpc::services::MechJeb::SmartASSAutopilotMode::advanced mode.
     */
    MechJeb::Direction advanced_direction();

    /**
     * The direction in krpc::services::MechJeb::SmartASS::advanced_reference().
     *
     * Applies in the krpc::services::MechJeb::SmartASSAutopilotMode::advanced mode.
     */
    void set_advanced_direction(MechJeb::Direction value);

    /**
     * The reference frame of krpc::services::MechJeb::SmartASS::advanced_direction(). Throws an exception if
     * MechJeb uses a reference this enumeration lacks.
     *
     * Applies in the krpc::services::MechJeb::SmartASSAutopilotMode::advanced mode.
     */
    MechJeb::AttitudeReference advanced_reference();

    /**
     * The reference frame of krpc::services::MechJeb::SmartASS::advanced_direction(). Throws an exception if
     * MechJeb uses a reference this enumeration lacks.
     *
     * Applies in the krpc::services::MechJeb::SmartASSAutopilotMode::advanced mode.
     */
    void set_advanced_reference(MechJeb::AttitudeReference value);

    /**
     * The autopilot mode. Throws an exception if set to
     * krpc::services::MechJeb::SmartASSAutopilotMode::automatic.
     *
     * Call krpc::services::MechJeb::SmartASS::update() to apply a change.
     */
    MechJeb::SmartASSAutopilotMode autopilot_mode();

    /**
     * The autopilot mode. Throws an exception if set to
     * krpc::services::MechJeb::SmartASSAutopilotMode::automatic.
     *
     * Call krpc::services::MechJeb::SmartASS::update() to apply a change.
     */
    void set_autopilot_mode(MechJeb::SmartASSAutopilotMode value);

    /**
     * Whether the autopilot controls the pitch in the krpc::services::MechJeb::SmartASSAutopilotMode::surface,
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    bool force_pitch();

    /**
     * Whether the autopilot controls the pitch in the krpc::services::MechJeb::SmartASSAutopilotMode::surface,
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    void set_force_pitch(bool value);

    /**
     * Whether the autopilot controls the roll.
     */
    bool force_roll();

    /**
     * Whether the autopilot controls the roll.
     */
    void set_force_roll(bool value);

    /**
     * Whether the autopilot controls the yaw in the krpc::services::MechJeb::SmartASSAutopilotMode::surface,
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    bool force_yaw();

    /**
     * Whether the autopilot controls the yaw in the krpc::services::MechJeb::SmartASSAutopilotMode::surface,
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    void set_force_yaw(bool value);

    /**
     * The mode of the window, which selects its buttons and nothing else.
     * Throws an exception if set to krpc::services::MechJeb::SmartASSInterfaceMode::automatic.
     */
    MechJeb::SmartASSInterfaceMode interface_mode();

    /**
     * The mode of the window, which selects its buttons and nothing else.
     * Throws an exception if set to krpc::services::MechJeb::SmartASSInterfaceMode::automatic.
     */
    void set_interface_mode(MechJeb::SmartASSInterfaceMode value);

    /**
     * The roll, in degrees. 0 is top side up.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_roll(), and applies in every mode but
     * krpc::services::MechJeb::SmartASSAutopilotMode::kill_rot and the surface modes.
     */
    double roll();

    /**
     * The roll, in degrees. 0 is top side up.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_roll(), and applies in every mode but
     * krpc::services::MechJeb::SmartASSAutopilotMode::kill_rot and the surface modes.
     */
    void set_roll(double value);

    /**
     * The heading, in degrees.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_yaw(), and applies in the krpc::services::MechJeb::SmartASSAutopilotMode::surface
     * mode.
     */
    double surface_heading();

    /**
     * The heading, in degrees.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_yaw(), and applies in the krpc::services::MechJeb::SmartASSAutopilotMode::surface
     * mode.
     */
    void set_surface_heading(double value);

    /**
     * The pitch above the horizon, in degrees. 90 is straight up.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_pitch(), and applies in the krpc::services::MechJeb::SmartASSAutopilotMode::surface
     * mode.
     */
    double surface_pitch();

    /**
     * The pitch above the horizon, in degrees. 90 is straight up.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_pitch(), and applies in the krpc::services::MechJeb::SmartASSAutopilotMode::surface
     * mode.
     */
    void set_surface_pitch(double value);

    /**
     * The roll, in degrees. 0 is top side up.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_roll(), and applies in the krpc::services::MechJeb::SmartASSAutopilotMode::surface
     * mode.
     */
    double surface_roll();

    /**
     * The roll, in degrees. 0 is top side up.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_roll(), and applies in the krpc::services::MechJeb::SmartASSAutopilotMode::surface
     * mode.
     */
    void set_surface_roll(double value);

    /**
     * The pitch from the surface velocity, in degrees.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_pitch(), and applies in the
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    double surface_vel_pitch();

    /**
     * The pitch from the surface velocity, in degrees.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_pitch(), and applies in the
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    void set_surface_vel_pitch(double value);

    /**
     * The roll, in degrees. 0 is top side up.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_roll(), and applies in the
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    double surface_vel_roll();

    /**
     * The roll, in degrees. 0 is top side up.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_roll(), and applies in the
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    void set_surface_vel_roll(double value);

    /**
     * The yaw from the surface velocity, in degrees.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_yaw(), and applies in the
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    double surface_vel_yaw();

    /**
     * The yaw from the surface velocity, in degrees.
     *
     * Requires krpc::services::MechJeb::SmartASS::force_yaw(), and applies in the
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_prograde and
     * krpc::services::MechJeb::SmartASSAutopilotMode::surface_retrograde modes.
     */
    void set_surface_vel_yaw(double value);

    ::krpc::Stream<void> update_stream(bool reset_pid);

    ::krpc::Stream<MechJeb::Direction> advanced_direction_stream();

    ::krpc::Stream<MechJeb::AttitudeReference> advanced_reference_stream();

    ::krpc::Stream<MechJeb::SmartASSAutopilotMode> autopilot_mode_stream();

    ::krpc::Stream<bool> force_pitch_stream();

    ::krpc::Stream<bool> force_roll_stream();

    ::krpc::Stream<bool> force_yaw_stream();

    ::krpc::Stream<MechJeb::SmartASSInterfaceMode> interface_mode_stream();

    ::krpc::Stream<double> roll_stream();

    ::krpc::Stream<double> surface_heading_stream();

    ::krpc::Stream<double> surface_pitch_stream();

    ::krpc::Stream<double> surface_roll_stream();

    ::krpc::Stream<double> surface_vel_pitch_stream();

    ::krpc::Stream<double> surface_vel_roll_stream();

    ::krpc::Stream<double> surface_vel_yaw_stream();

    ::krpc::schema::ProcedureCall update_call(bool reset_pid);

    ::krpc::schema::ProcedureCall advanced_direction_call();

    ::krpc::schema::ProcedureCall set_advanced_direction_call(MechJeb::Direction value);

    ::krpc::schema::ProcedureCall advanced_reference_call();

    ::krpc::schema::ProcedureCall set_advanced_reference_call(MechJeb::AttitudeReference value);

    ::krpc::schema::ProcedureCall autopilot_mode_call();

    ::krpc::schema::ProcedureCall set_autopilot_mode_call(MechJeb::SmartASSAutopilotMode value);

    ::krpc::schema::ProcedureCall force_pitch_call();

    ::krpc::schema::ProcedureCall set_force_pitch_call(bool value);

    ::krpc::schema::ProcedureCall force_roll_call();

    ::krpc::schema::ProcedureCall set_force_roll_call(bool value);

    ::krpc::schema::ProcedureCall force_yaw_call();

    ::krpc::schema::ProcedureCall set_force_yaw_call(bool value);

    ::krpc::schema::ProcedureCall interface_mode_call();

    ::krpc::schema::ProcedureCall set_interface_mode_call(MechJeb::SmartASSInterfaceMode value);

    ::krpc::schema::ProcedureCall roll_call();

    ::krpc::schema::ProcedureCall set_roll_call(double value);

    ::krpc::schema::ProcedureCall surface_heading_call();

    ::krpc::schema::ProcedureCall set_surface_heading_call(double value);

    ::krpc::schema::ProcedureCall surface_pitch_call();

    ::krpc::schema::ProcedureCall set_surface_pitch_call(double value);

    ::krpc::schema::ProcedureCall surface_roll_call();

    ::krpc::schema::ProcedureCall set_surface_roll_call(double value);

    ::krpc::schema::ProcedureCall surface_vel_pitch_call();

    ::krpc::schema::ProcedureCall set_surface_vel_pitch_call(double value);

    ::krpc::schema::ProcedureCall surface_vel_roll_call();

    ::krpc::schema::ProcedureCall set_surface_vel_roll_call(double value);

    ::krpc::schema::ProcedureCall surface_vel_yaw_call();

    ::krpc::schema::ProcedureCall set_surface_vel_yaw_call(double value);

    static ::krpc::schema::ProcedureCall update_call_template();

    static ::krpc::schema::ProcedureCall advanced_direction_call_template();

    static ::krpc::schema::ProcedureCall set_advanced_direction_call_template();

    static ::krpc::schema::ProcedureCall advanced_reference_call_template();

    static ::krpc::schema::ProcedureCall set_advanced_reference_call_template();

    static ::krpc::schema::ProcedureCall autopilot_mode_call_template();

    static ::krpc::schema::ProcedureCall set_autopilot_mode_call_template();

    static ::krpc::schema::ProcedureCall force_pitch_call_template();

    static ::krpc::schema::ProcedureCall set_force_pitch_call_template();

    static ::krpc::schema::ProcedureCall force_roll_call_template();

    static ::krpc::schema::ProcedureCall set_force_roll_call_template();

    static ::krpc::schema::ProcedureCall force_yaw_call_template();

    static ::krpc::schema::ProcedureCall set_force_yaw_call_template();

    static ::krpc::schema::ProcedureCall interface_mode_call_template();

    static ::krpc::schema::ProcedureCall set_interface_mode_call_template();

    static ::krpc::schema::ProcedureCall roll_call_template();

    static ::krpc::schema::ProcedureCall set_roll_call_template();

    static ::krpc::schema::ProcedureCall surface_heading_call_template();

    static ::krpc::schema::ProcedureCall set_surface_heading_call_template();

    static ::krpc::schema::ProcedureCall surface_pitch_call_template();

    static ::krpc::schema::ProcedureCall set_surface_pitch_call_template();

    static ::krpc::schema::ProcedureCall surface_roll_call_template();

    static ::krpc::schema::ProcedureCall set_surface_roll_call_template();

    static ::krpc::schema::ProcedureCall surface_vel_pitch_call_template();

    static ::krpc::schema::ProcedureCall set_surface_vel_pitch_call_template();

    static ::krpc::schema::ProcedureCall surface_vel_roll_call_template();

    static ::krpc::schema::ProcedureCall set_surface_vel_roll_call_template();

    static ::krpc::schema::ProcedureCall surface_vel_yaw_call_template();

    static ::krpc::schema::ProcedureCall set_surface_vel_yaw_call_template();
  };

  /**
   * The Smart RCS window, which holds a velocity with RCS.
   */
  class SmartRCS : public ::krpc::RemoteObject<SmartRCS> {
   public:
    SmartRCS();
    SmartRCS(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Whether Smart RCS turns off when an autopilot takes control.
     */
    bool auto_disable_smart_rcs();

    /**
     * Whether Smart RCS turns off when an autopilot takes control.
     */
    void set_auto_disable_smart_rcs(bool value);

    /**
     * The mode. Throws an exception if set to krpc::services::MechJeb::SmartRCSMode::zero_velocity,
     * which MechJeb 2.15 removed.
     */
    MechJeb::SmartRCSMode mode();

    /**
     * The mode. Throws an exception if set to krpc::services::MechJeb::SmartRCSMode::zero_velocity,
     * which MechJeb 2.15 removed.
     */
    void set_mode(MechJeb::SmartRCSMode value);

    /**
     * Whether to use the RCS for rotation.
     */
    bool rcs_for_rotation();

    /**
     * Whether to use the RCS for rotation.
     */
    void set_rcs_for_rotation(bool value);

    /**
     * Whether to throttle the RCS when the engines are off.
     */
    bool rcs_throttle();

    /**
     * Whether to throttle the RCS when the engines are off.
     */
    void set_rcs_throttle(bool value);

    ::krpc::Stream<bool> auto_disable_smart_rcs_stream();

    ::krpc::Stream<MechJeb::SmartRCSMode> mode_stream();

    ::krpc::Stream<bool> rcs_for_rotation_stream();

    ::krpc::Stream<bool> rcs_throttle_stream();

    ::krpc::schema::ProcedureCall auto_disable_smart_rcs_call();

    ::krpc::schema::ProcedureCall set_auto_disable_smart_rcs_call(bool value);

    ::krpc::schema::ProcedureCall mode_call();

    ::krpc::schema::ProcedureCall set_mode_call(MechJeb::SmartRCSMode value);

    ::krpc::schema::ProcedureCall rcs_for_rotation_call();

    ::krpc::schema::ProcedureCall set_rcs_for_rotation_call(bool value);

    ::krpc::schema::ProcedureCall rcs_throttle_call();

    ::krpc::schema::ProcedureCall set_rcs_throttle_call(bool value);

    static ::krpc::schema::ProcedureCall auto_disable_smart_rcs_call_template();

    static ::krpc::schema::ProcedureCall set_auto_disable_smart_rcs_call_template();

    static ::krpc::schema::ProcedureCall mode_call_template();

    static ::krpc::schema::ProcedureCall set_mode_call_template();

    static ::krpc::schema::ProcedureCall rcs_for_rotation_call_template();

    static ::krpc::schema::ProcedureCall set_rcs_for_rotation_call_template();

    static ::krpc::schema::ProcedureCall rcs_throttle_call_template();

    static ::krpc::schema::ProcedureCall set_rcs_throttle_call_template();
  };

  /**
   * The target controller, which holds MechJeb's target.
   *
   * Positions and directions are in world space, the coordinate system of the game's
   * physics.
   */
  class TargetController : public ::krpc::RemoteObject<TargetController> {
   public:
    TargetController();
    TargetController(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Set the target to a direction.
     * @param name The name of the target.
     *
     * Set the direction with krpc::services::MechJeb::TargetController::update_direction_target().
     */
    void set_direction_target(std::string name);

    /**
     * Set the direction of the direction target.
     * @param direction The world space direction.
     */
    void update_direction_target(std::tuple<double, double, double> direction);

    /**
     * Whether the vessel can align with the target, which it can with a docking port.
     * Throws an exception if there is no target.
     */
    bool can_align();

    /**
     * The distance to the target, in meters. Throws an exception if there is no target.
     */
    float distance();

    /**
     * The world space docking axis of the target. Throws an exception if there is no
     * target.
     */
    std::tuple<double, double, double> docking_axis();

    /**
     * Whether there is a target that is a vessel, a body or a direction target.
     */
    bool normal_target_exists();

    /**
     * The world space position of the target. Throws an exception if there is no target.
     */
    std::tuple<double, double, double> position();

    /**
     * Whether there is a target that is a position or a vessel.
     */
    bool position_target_exists();

    /**
     * The world space position of the vessel relative to the target. Throws an exception
     * if there is no target.
     */
    std::tuple<double, double, double> relative_position();

    /**
     * The world space velocity of the vessel relative to the target, in m/s.
     * Throws an exception if there is no target.
     */
    std::tuple<double, double, double> relative_velocity();

    /**
     * The orbit of the target. Throws an exception if there is no target, or the target
     * has no orbit.
     */
    SpaceCenter::Orbit target_orbit();

    ::krpc::Stream<void> set_direction_target_stream(std::string name);

    ::krpc::Stream<void> update_direction_target_stream(std::tuple<double, double, double> direction);

    ::krpc::Stream<bool> can_align_stream();

    ::krpc::Stream<float> distance_stream();

    ::krpc::Stream<std::tuple<double, double, double>> docking_axis_stream();

    ::krpc::Stream<bool> normal_target_exists_stream();

    ::krpc::Stream<std::tuple<double, double, double>> position_stream();

    ::krpc::Stream<bool> position_target_exists_stream();

    ::krpc::Stream<std::tuple<double, double, double>> relative_position_stream();

    ::krpc::Stream<std::tuple<double, double, double>> relative_velocity_stream();

    ::krpc::Stream<SpaceCenter::Orbit> target_orbit_stream();

    ::krpc::schema::ProcedureCall set_direction_target_call(std::string name);

    ::krpc::schema::ProcedureCall update_direction_target_call(std::tuple<double, double, double> direction);

    ::krpc::schema::ProcedureCall can_align_call();

    ::krpc::schema::ProcedureCall distance_call();

    ::krpc::schema::ProcedureCall docking_axis_call();

    ::krpc::schema::ProcedureCall normal_target_exists_call();

    ::krpc::schema::ProcedureCall position_call();

    ::krpc::schema::ProcedureCall position_target_exists_call();

    ::krpc::schema::ProcedureCall relative_position_call();

    ::krpc::schema::ProcedureCall relative_velocity_call();

    ::krpc::schema::ProcedureCall target_orbit_call();

    static ::krpc::schema::ProcedureCall set_direction_target_call_template();

    static ::krpc::schema::ProcedureCall update_direction_target_call_template();

    static ::krpc::schema::ProcedureCall can_align_call_template();

    static ::krpc::schema::ProcedureCall distance_call_template();

    static ::krpc::schema::ProcedureCall docking_axis_call_template();

    static ::krpc::schema::ProcedureCall normal_target_exists_call_template();

    static ::krpc::schema::ProcedureCall position_call_template();

    static ::krpc::schema::ProcedureCall position_target_exists_call_template();

    static ::krpc::schema::ProcedureCall relative_position_call_template();

    static ::krpc::schema::ProcedureCall relative_velocity_call_template();

    static ::krpc::schema::ProcedureCall target_orbit_call_template();
  };

  /**
   * The throttle limiters, which the Utilities and Ascent Settings windows show.
   */
  class ThrustLimiter : public ::krpc::RemoteObject<ThrustLimiter> {
   public:
    ThrustLimiter();
    ThrustLimiter(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Whether to fire the RCS forward to settle the fuel before the engines ignite.
     *
     * MechJeb shows this setting only with Real Fuels, as stock engines have
     * stable fuel.
     */
    bool auto_rcs_ullaging();

    /**
     * Whether to fire the RCS forward to settle the fuel before the engines ignite.
     *
     * MechJeb shows this setting only with Real Fuels, as stock engines have
     * stable fuel.
     */
    void set_auto_rcs_ullaging(bool value);

    /**
     * Whether the controller throttles the engines differentially to steer.
     */
    bool differential_throttle();

    /**
     * Whether the controller throttles the engines differentially to steer.
     */
    void set_differential_throttle(bool value);

    /**
     * The result of the differential throttle.
     */
    MechJeb::DifferentialThrottleStatus differential_throttle_status();

    /**
     * Whether to limit the throttle of electric engines to the available power.
     */
    bool electric_throttle();

    /**
     * Whether to limit the throttle of electric engines to the available power.
     */
    void set_electric_throttle(bool value);

    /**
     * The charge level at which electric engines run at full throttle, between 0 and 1.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::electric_throttle().
     */
    double electric_throttle_hi();

    /**
     * The charge level at which electric engines run at full throttle, between 0 and 1.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::electric_throttle().
     */
    void set_electric_throttle_hi(double value);

    /**
     * The charge level at which electric engines stop, between 0 and 1.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::electric_throttle().
     */
    double electric_throttle_lo();

    /**
     * The charge level at which electric engines stop, between 0 and 1.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::electric_throttle().
     */
    void set_electric_throttle_lo(double value);

    /**
     * The safety margin of the jet engines' air intake, as a percentage.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_to_prevent_flameout().
     */
    double flameout_safety_pct();

    /**
     * The safety margin of the jet engines' air intake, as a percentage.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_to_prevent_flameout().
     */
    void set_flameout_safety_pct(double value);

    /**
     * Whether to limit the acceleration.
     */
    bool limit_acceleration();

    /**
     * Whether to limit the acceleration.
     */
    void set_limit_acceleration(bool value);

    /**
     * Whether to limit the dynamic pressure.
     */
    bool limit_dynamic_pressure();

    /**
     * Whether to limit the dynamic pressure.
     */
    void set_limit_dynamic_pressure(bool value);

    /**
     * Whether to limit the throttle.
     */
    bool limit_throttle();

    /**
     * Whether to limit the throttle.
     */
    void set_limit_throttle(bool value);

    /**
     * Whether to limit the throttle to keep jet engines from flaming out.
     */
    bool limit_to_prevent_flameout();

    /**
     * Whether to limit the throttle to keep jet engines from flaming out.
     */
    void set_limit_to_prevent_flameout(bool value);

    /**
     * Whether to limit the throttle to keep parts from overheating.
     */
    bool limit_to_prevent_overheats();

    /**
     * Whether to limit the throttle to keep parts from overheating.
     */
    void set_limit_to_prevent_overheats(bool value);

    /**
     * Whether to hold the throttle at zero while the engines' fuel is unstable.
     *
     * MechJeb shows this setting only with Real Fuels, as stock engines have
     * stable fuel.
     */
    bool limit_to_prevent_unstable_ignition();

    /**
     * Whether to hold the throttle at zero while the engines' fuel is unstable.
     *
     * MechJeb shows this setting only with Real Fuels, as stock engines have
     * stable fuel.
     */
    void set_limit_to_prevent_unstable_ignition(bool value);

    /**
     * The limiter that limits the throttle now.
     */
    MechJeb::LimitMode limiter();

    /**
     * Whether to keep the throttle above krpc::services::MechJeb::ThrustLimiter::min_throttle().
     */
    bool limiter_min_throttle();

    /**
     * Whether to keep the throttle above krpc::services::MechJeb::ThrustLimiter::min_throttle().
     */
    void set_limiter_min_throttle(bool value);

    /**
     * Whether the controller opens and closes the air intakes.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_to_prevent_flameout().
     */
    bool manage_intakes();

    /**
     * Whether the controller opens and closes the air intakes.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_to_prevent_flameout().
     */
    void set_manage_intakes(bool value);

    /**
     * The largest acceleration, in m/s².
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_acceleration().
     */
    double max_acceleration();

    /**
     * The largest acceleration, in m/s².
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_acceleration().
     */
    void set_max_acceleration(double value);

    /**
     * The largest dynamic pressure, in pascals.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_dynamic_pressure().
     */
    double max_dynamic_pressure();

    /**
     * The largest dynamic pressure, in pascals.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_dynamic_pressure().
     */
    void set_max_dynamic_pressure(double value);

    /**
     * The largest throttle, between 0 and 1.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_throttle().
     */
    double max_throttle();

    /**
     * The largest throttle, between 0 and 1.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limit_throttle().
     */
    void set_max_throttle(double value);

    /**
     * The smallest throttle, between 0 and 1.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limiter_min_throttle().
     */
    double min_throttle();

    /**
     * The smallest throttle, between 0 and 1.
     *
     * Requires krpc::services::MechJeb::ThrustLimiter::limiter_min_throttle().
     */
    void set_min_throttle(double value);

    ::krpc::Stream<bool> auto_rcs_ullaging_stream();

    ::krpc::Stream<bool> differential_throttle_stream();

    ::krpc::Stream<MechJeb::DifferentialThrottleStatus> differential_throttle_status_stream();

    ::krpc::Stream<bool> electric_throttle_stream();

    ::krpc::Stream<double> electric_throttle_hi_stream();

    ::krpc::Stream<double> electric_throttle_lo_stream();

    ::krpc::Stream<double> flameout_safety_pct_stream();

    ::krpc::Stream<bool> limit_acceleration_stream();

    ::krpc::Stream<bool> limit_dynamic_pressure_stream();

    ::krpc::Stream<bool> limit_throttle_stream();

    ::krpc::Stream<bool> limit_to_prevent_flameout_stream();

    ::krpc::Stream<bool> limit_to_prevent_overheats_stream();

    ::krpc::Stream<bool> limit_to_prevent_unstable_ignition_stream();

    ::krpc::Stream<MechJeb::LimitMode> limiter_stream();

    ::krpc::Stream<bool> limiter_min_throttle_stream();

    ::krpc::Stream<bool> manage_intakes_stream();

    ::krpc::Stream<double> max_acceleration_stream();

    ::krpc::Stream<double> max_dynamic_pressure_stream();

    ::krpc::Stream<double> max_throttle_stream();

    ::krpc::Stream<double> min_throttle_stream();

    ::krpc::schema::ProcedureCall auto_rcs_ullaging_call();

    ::krpc::schema::ProcedureCall set_auto_rcs_ullaging_call(bool value);

    ::krpc::schema::ProcedureCall differential_throttle_call();

    ::krpc::schema::ProcedureCall set_differential_throttle_call(bool value);

    ::krpc::schema::ProcedureCall differential_throttle_status_call();

    ::krpc::schema::ProcedureCall electric_throttle_call();

    ::krpc::schema::ProcedureCall set_electric_throttle_call(bool value);

    ::krpc::schema::ProcedureCall electric_throttle_hi_call();

    ::krpc::schema::ProcedureCall set_electric_throttle_hi_call(double value);

    ::krpc::schema::ProcedureCall electric_throttle_lo_call();

    ::krpc::schema::ProcedureCall set_electric_throttle_lo_call(double value);

    ::krpc::schema::ProcedureCall flameout_safety_pct_call();

    ::krpc::schema::ProcedureCall set_flameout_safety_pct_call(double value);

    ::krpc::schema::ProcedureCall limit_acceleration_call();

    ::krpc::schema::ProcedureCall set_limit_acceleration_call(bool value);

    ::krpc::schema::ProcedureCall limit_dynamic_pressure_call();

    ::krpc::schema::ProcedureCall set_limit_dynamic_pressure_call(bool value);

    ::krpc::schema::ProcedureCall limit_throttle_call();

    ::krpc::schema::ProcedureCall set_limit_throttle_call(bool value);

    ::krpc::schema::ProcedureCall limit_to_prevent_flameout_call();

    ::krpc::schema::ProcedureCall set_limit_to_prevent_flameout_call(bool value);

    ::krpc::schema::ProcedureCall limit_to_prevent_overheats_call();

    ::krpc::schema::ProcedureCall set_limit_to_prevent_overheats_call(bool value);

    ::krpc::schema::ProcedureCall limit_to_prevent_unstable_ignition_call();

    ::krpc::schema::ProcedureCall set_limit_to_prevent_unstable_ignition_call(bool value);

    ::krpc::schema::ProcedureCall limiter_call();

    ::krpc::schema::ProcedureCall limiter_min_throttle_call();

    ::krpc::schema::ProcedureCall set_limiter_min_throttle_call(bool value);

    ::krpc::schema::ProcedureCall manage_intakes_call();

    ::krpc::schema::ProcedureCall set_manage_intakes_call(bool value);

    ::krpc::schema::ProcedureCall max_acceleration_call();

    ::krpc::schema::ProcedureCall set_max_acceleration_call(double value);

    ::krpc::schema::ProcedureCall max_dynamic_pressure_call();

    ::krpc::schema::ProcedureCall set_max_dynamic_pressure_call(double value);

    ::krpc::schema::ProcedureCall max_throttle_call();

    ::krpc::schema::ProcedureCall set_max_throttle_call(double value);

    ::krpc::schema::ProcedureCall min_throttle_call();

    ::krpc::schema::ProcedureCall set_min_throttle_call(double value);

    static ::krpc::schema::ProcedureCall auto_rcs_ullaging_call_template();

    static ::krpc::schema::ProcedureCall set_auto_rcs_ullaging_call_template();

    static ::krpc::schema::ProcedureCall differential_throttle_call_template();

    static ::krpc::schema::ProcedureCall set_differential_throttle_call_template();

    static ::krpc::schema::ProcedureCall differential_throttle_status_call_template();

    static ::krpc::schema::ProcedureCall electric_throttle_call_template();

    static ::krpc::schema::ProcedureCall set_electric_throttle_call_template();

    static ::krpc::schema::ProcedureCall electric_throttle_hi_call_template();

    static ::krpc::schema::ProcedureCall set_electric_throttle_hi_call_template();

    static ::krpc::schema::ProcedureCall electric_throttle_lo_call_template();

    static ::krpc::schema::ProcedureCall set_electric_throttle_lo_call_template();

    static ::krpc::schema::ProcedureCall flameout_safety_pct_call_template();

    static ::krpc::schema::ProcedureCall set_flameout_safety_pct_call_template();

    static ::krpc::schema::ProcedureCall limit_acceleration_call_template();

    static ::krpc::schema::ProcedureCall set_limit_acceleration_call_template();

    static ::krpc::schema::ProcedureCall limit_dynamic_pressure_call_template();

    static ::krpc::schema::ProcedureCall set_limit_dynamic_pressure_call_template();

    static ::krpc::schema::ProcedureCall limit_throttle_call_template();

    static ::krpc::schema::ProcedureCall set_limit_throttle_call_template();

    static ::krpc::schema::ProcedureCall limit_to_prevent_flameout_call_template();

    static ::krpc::schema::ProcedureCall set_limit_to_prevent_flameout_call_template();

    static ::krpc::schema::ProcedureCall limit_to_prevent_overheats_call_template();

    static ::krpc::schema::ProcedureCall set_limit_to_prevent_overheats_call_template();

    static ::krpc::schema::ProcedureCall limit_to_prevent_unstable_ignition_call_template();

    static ::krpc::schema::ProcedureCall set_limit_to_prevent_unstable_ignition_call_template();

    static ::krpc::schema::ProcedureCall limiter_call_template();

    static ::krpc::schema::ProcedureCall limiter_min_throttle_call_template();

    static ::krpc::schema::ProcedureCall set_limiter_min_throttle_call_template();

    static ::krpc::schema::ProcedureCall manage_intakes_call_template();

    static ::krpc::schema::ProcedureCall set_manage_intakes_call_template();

    static ::krpc::schema::ProcedureCall max_acceleration_call_template();

    static ::krpc::schema::ProcedureCall set_max_acceleration_call_template();

    static ::krpc::schema::ProcedureCall max_dynamic_pressure_call_template();

    static ::krpc::schema::ProcedureCall set_max_dynamic_pressure_call_template();

    static ::krpc::schema::ProcedureCall max_throttle_call_template();

    static ::krpc::schema::ProcedureCall set_max_throttle_call_template();

    static ::krpc::schema::ProcedureCall min_throttle_call_template();

    static ::krpc::schema::ProcedureCall set_min_throttle_call_template();
  };

  /**
   * The time of a maneuver.
   */
  class TimeSelector : public ::krpc::RemoteObject<TimeSelector> {
   public:
    TimeSelector();
    TimeSelector(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The altitude, in meters.
     *
     * Applies to krpc::services::MechJeb::TimeReference::altitude.
     */
    double circularize_altitude();

    /**
     * The altitude, in meters.
     *
     * Applies to krpc::services::MechJeb::TimeReference::altitude.
     */
    void set_circularize_altitude(double value);

    /**
     * The time from now, in seconds.
     *
     * Applies to krpc::services::MechJeb::TimeReference::x_from_now.
     */
    double lead_time();

    /**
     * The time from now, in seconds.
     *
     * Applies to krpc::services::MechJeb::TimeReference::x_from_now.
     */
    void set_lead_time(double value);

    /**
     * The time reference. Throws an exception if set to a reference the operation does
     * not allow.
     */
    MechJeb::TimeReference time_reference();

    /**
     * The time reference. Throws an exception if set to a reference the operation does
     * not allow.
     */
    void set_time_reference(MechJeb::TimeReference value);

    ::krpc::Stream<double> circularize_altitude_stream();

    ::krpc::Stream<double> lead_time_stream();

    ::krpc::Stream<MechJeb::TimeReference> time_reference_stream();

    ::krpc::schema::ProcedureCall circularize_altitude_call();

    ::krpc::schema::ProcedureCall set_circularize_altitude_call(double value);

    ::krpc::schema::ProcedureCall lead_time_call();

    ::krpc::schema::ProcedureCall set_lead_time_call(double value);

    ::krpc::schema::ProcedureCall time_reference_call();

    ::krpc::schema::ProcedureCall set_time_reference_call(MechJeb::TimeReference value);

    static ::krpc::schema::ProcedureCall circularize_altitude_call_template();

    static ::krpc::schema::ProcedureCall set_circularize_altitude_call_template();

    static ::krpc::schema::ProcedureCall lead_time_call_template();

    static ::krpc::schema::ProcedureCall set_lead_time_call_template();

    static ::krpc::schema::ProcedureCall time_reference_call_template();

    static ::krpc::schema::ProcedureCall set_time_reference_call_template();
  };

  /**
   * The Translatron window, which holds a speed.
   */
  class Translatron : public ::krpc::RemoteObject<Translatron> {
   public:
    Translatron();
    Translatron(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Abort: separate all but the last stage and engage the landing autopilot. A call
     * during an abort cancels it.
     */
    void panic_switch();

    /**
     * Whether to cancel the horizontal speed.
     */
    bool kill_horizontal_speed();

    /**
     * Whether to cancel the horizontal speed.
     */
    void set_kill_horizontal_speed(bool value);

    /**
     * The mode. Throws an exception if set to krpc::services::MechJeb::TranslatronMode::keep_relative
     * or krpc::services::MechJeb::TranslatronMode::direct.
     */
    MechJeb::TranslatronMode mode();

    /**
     * The mode. Throws an exception if set to krpc::services::MechJeb::TranslatronMode::keep_relative
     * or krpc::services::MechJeb::TranslatronMode::direct.
     */
    void set_mode(MechJeb::TranslatronMode value);

    /**
     * The speed to hold, in m/s.
     */
    double translation_speed();

    /**
     * The speed to hold, in m/s.
     */
    void set_translation_speed(double value);

    ::krpc::Stream<void> panic_switch_stream();

    ::krpc::Stream<bool> kill_horizontal_speed_stream();

    ::krpc::Stream<MechJeb::TranslatronMode> mode_stream();

    ::krpc::Stream<double> translation_speed_stream();

    ::krpc::schema::ProcedureCall panic_switch_call();

    ::krpc::schema::ProcedureCall kill_horizontal_speed_call();

    ::krpc::schema::ProcedureCall set_kill_horizontal_speed_call(bool value);

    ::krpc::schema::ProcedureCall mode_call();

    ::krpc::schema::ProcedureCall set_mode_call(MechJeb::TranslatronMode value);

    ::krpc::schema::ProcedureCall translation_speed_call();

    ::krpc::schema::ProcedureCall set_translation_speed_call(double value);

    static ::krpc::schema::ProcedureCall panic_switch_call_template();

    static ::krpc::schema::ProcedureCall kill_horizontal_speed_call_template();

    static ::krpc::schema::ProcedureCall set_kill_horizontal_speed_call_template();

    static ::krpc::schema::ProcedureCall mode_call_template();

    static ::krpc::schema::ProcedureCall set_mode_call_template();

    static ::krpc::schema::ProcedureCall translation_speed_call_template();

    static ::krpc::schema::ProcedureCall set_translation_speed_call_template();
  };

  /**
   * The Utilities window, which holds the autostaging and throttle settings, and deploys
   * the solar panels and antennas.
   */
  class Utilities : public ::krpc::RemoteObject<Utilities> {
   public:
    Utilities();
    Utilities(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The deployable antennas.
     */
    MechJeb::DeployableController antennas();

    /**
     * The solar panels.
     */
    MechJeb::DeployableController solar_panels();

    /**
     * The autostaging settings. The same object as krpc::services::MechJeb::AscentSettings::staging().
     */
    MechJeb::Autostaging staging();

    /**
     * The throttle limiters. The same object as krpc::services::MechJeb::AscentSettings::thrust().
     */
    MechJeb::ThrustLimiter thrust();

    ::krpc::Stream<MechJeb::DeployableController> antennas_stream();

    ::krpc::Stream<MechJeb::DeployableController> solar_panels_stream();

    ::krpc::Stream<MechJeb::Autostaging> staging_stream();

    ::krpc::Stream<MechJeb::ThrustLimiter> thrust_stream();

    ::krpc::schema::ProcedureCall antennas_call();

    ::krpc::schema::ProcedureCall solar_panels_call();

    ::krpc::schema::ProcedureCall staging_call();

    ::krpc::schema::ProcedureCall thrust_call();

    static ::krpc::schema::ProcedureCall antennas_call_template();

    static ::krpc::schema::ProcedureCall solar_panels_call_template();

    static ::krpc::schema::ProcedureCall staging_call_template();

    static ::krpc::schema::ProcedureCall thrust_call_template();
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::MechJeb::AscentLaunchMode& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::AscentType& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::AttitudeController& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::AttitudeReference& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::DifferentialThrottleStatus& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::Direction& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::LimitMode& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::SmartASSAutopilotMode& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::SmartASSInterfaceMode& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::SmartRCSMode& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::TimeReference& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::MechJeb::TranslatronMode& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::MechJeb::AscentLaunchMode& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::AscentLaunchMode>(x);
  }

  inline void decode(services::MechJeb::AscentType& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::AscentType>(x);
  }

  inline void decode(services::MechJeb::AttitudeController& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::AttitudeController>(x);
  }

  inline void decode(services::MechJeb::AttitudeReference& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::AttitudeReference>(x);
  }

  inline void decode(services::MechJeb::DifferentialThrottleStatus& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::DifferentialThrottleStatus>(x);
  }

  inline void decode(services::MechJeb::Direction& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::Direction>(x);
  }

  inline void decode(services::MechJeb::LimitMode& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::LimitMode>(x);
  }

  inline void decode(services::MechJeb::SmartASSAutopilotMode& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::SmartASSAutopilotMode>(x);
  }

  inline void decode(services::MechJeb::SmartASSInterfaceMode& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::SmartASSInterfaceMode>(x);
  }

  inline void decode(services::MechJeb::SmartRCSMode& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::SmartRCSMode>(x);
  }

  inline void decode(services::MechJeb::TimeReference& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::TimeReference>(x);
  }

  inline void decode(services::MechJeb::TranslatronMode& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::MechJeb::TranslatronMode>(x);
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

inline MechJeb::MechJeb(const ::krpc::Connection& connection):
  RemoteService(connection) {
  _connection.add_exception_thrower(
    "MechJeb", "MJServiceException",
    [] (const std::string& msg) { throw MJServiceException(msg); });
  _connection.add_exception_thrower(
    "MechJeb", "OperationException",
    [] (const std::string& msg) { throw OperationException(msg); });
}

inline MechJeb::AircraftApproach MechJeb::aircraft_approach() {
  auto _data = this->_connection.invoke("MechJeb", "get_AircraftApproach", {}, ::krpc::Connection::Returns::value);
  MechJeb::AircraftApproach _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::AircraftAutopilot MechJeb::aircraft_autopilot() {
  auto _data = this->_connection.invoke("MechJeb", "get_AircraftAutopilot", {}, ::krpc::Connection::Returns::value);
  MechJeb::AircraftAutopilot _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::AscentGuidance MechJeb::ascent_guidance() {
  auto _data = this->_connection.invoke("MechJeb", "get_AscentGuidance", {}, ::krpc::Connection::Returns::value);
  MechJeb::AscentGuidance _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::AttitudeAdjustment MechJeb::attitude_adjustment() {
  auto _data = this->_connection.invoke("MechJeb", "get_AttitudeAdjustment", {}, ::krpc::Connection::Returns::value);
  MechJeb::AttitudeAdjustment _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::available() {
  auto _data = this->_connection.invoke("MechJeb", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::DockingAutopilot MechJeb::docking_autopilot() {
  auto _data = this->_connection.invoke("MechJeb", "get_DockingAutopilot", {}, ::krpc::Connection::Returns::value);
  MechJeb::DockingAutopilot _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::LandingGuidance MechJeb::landing_guidance() {
  auto _data = this->_connection.invoke("MechJeb", "get_LandingGuidance", {}, ::krpc::Connection::Returns::value);
  MechJeb::LandingGuidance _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::ManeuverPlanner MechJeb::maneuver_planner() {
  auto _data = this->_connection.invoke("MechJeb", "get_ManeuverPlanner", {}, ::krpc::Connection::Returns::value);
  MechJeb::ManeuverPlanner _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::ready() {
  auto _data = this->_connection.invoke("MechJeb", "get_Ready", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::RendezvousAutopilot MechJeb::rendezvous_autopilot() {
  auto _data = this->_connection.invoke("MechJeb", "get_RendezvousAutopilot", {}, ::krpc::Connection::Returns::value);
  MechJeb::RendezvousAutopilot _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::RoverAutopilot MechJeb::rover_autopilot() {
  auto _data = this->_connection.invoke("MechJeb", "get_RoverAutopilot", {}, ::krpc::Connection::Returns::value);
  MechJeb::RoverAutopilot _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::SmartASS MechJeb::smart_ass() {
  auto _data = this->_connection.invoke("MechJeb", "get_SmartASS", {}, ::krpc::Connection::Returns::value);
  MechJeb::SmartASS _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::SmartRCS MechJeb::smart_rcs() {
  auto _data = this->_connection.invoke("MechJeb", "get_SmartRCS", {}, ::krpc::Connection::Returns::value);
  MechJeb::SmartRCS _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::TargetController MechJeb::target_controller() {
  auto _data = this->_connection.invoke("MechJeb", "get_TargetController", {}, ::krpc::Connection::Returns::value);
  MechJeb::TargetController _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::Translatron MechJeb::translatron() {
  auto _data = this->_connection.invoke("MechJeb", "get_Translatron", {}, ::krpc::Connection::Returns::value);
  MechJeb::Translatron _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::Utilities MechJeb::utilities() {
  auto _data = this->_connection.invoke("MechJeb", "get_Utilities", {}, ::krpc::Connection::Returns::value);
  MechJeb::Utilities _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<MechJeb::AircraftApproach> MechJeb::aircraft_approach_stream() {
  return ::krpc::Stream<MechJeb::AircraftApproach>(this->_connection, this->_connection.build_call("MechJeb", "get_AircraftApproach"));
}

inline ::krpc::Stream<MechJeb::AircraftAutopilot> MechJeb::aircraft_autopilot_stream() {
  return ::krpc::Stream<MechJeb::AircraftAutopilot>(this->_connection, this->_connection.build_call("MechJeb", "get_AircraftAutopilot"));
}

inline ::krpc::Stream<MechJeb::AscentGuidance> MechJeb::ascent_guidance_stream() {
  return ::krpc::Stream<MechJeb::AscentGuidance>(this->_connection, this->_connection.build_call("MechJeb", "get_AscentGuidance"));
}

inline ::krpc::Stream<MechJeb::AttitudeAdjustment> MechJeb::attitude_adjustment_stream() {
  return ::krpc::Stream<MechJeb::AttitudeAdjustment>(this->_connection, this->_connection.build_call("MechJeb", "get_AttitudeAdjustment"));
}

inline ::krpc::Stream<bool> MechJeb::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "get_Available"));
}

inline ::krpc::Stream<MechJeb::DockingAutopilot> MechJeb::docking_autopilot_stream() {
  return ::krpc::Stream<MechJeb::DockingAutopilot>(this->_connection, this->_connection.build_call("MechJeb", "get_DockingAutopilot"));
}

inline ::krpc::Stream<MechJeb::LandingGuidance> MechJeb::landing_guidance_stream() {
  return ::krpc::Stream<MechJeb::LandingGuidance>(this->_connection, this->_connection.build_call("MechJeb", "get_LandingGuidance"));
}

inline ::krpc::Stream<MechJeb::ManeuverPlanner> MechJeb::maneuver_planner_stream() {
  return ::krpc::Stream<MechJeb::ManeuverPlanner>(this->_connection, this->_connection.build_call("MechJeb", "get_ManeuverPlanner"));
}

inline ::krpc::Stream<bool> MechJeb::ready_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "get_Ready"));
}

inline ::krpc::Stream<MechJeb::RendezvousAutopilot> MechJeb::rendezvous_autopilot_stream() {
  return ::krpc::Stream<MechJeb::RendezvousAutopilot>(this->_connection, this->_connection.build_call("MechJeb", "get_RendezvousAutopilot"));
}

inline ::krpc::Stream<MechJeb::RoverAutopilot> MechJeb::rover_autopilot_stream() {
  return ::krpc::Stream<MechJeb::RoverAutopilot>(this->_connection, this->_connection.build_call("MechJeb", "get_RoverAutopilot"));
}

inline ::krpc::Stream<MechJeb::SmartASS> MechJeb::smart_ass_stream() {
  return ::krpc::Stream<MechJeb::SmartASS>(this->_connection, this->_connection.build_call("MechJeb", "get_SmartASS"));
}

inline ::krpc::Stream<MechJeb::SmartRCS> MechJeb::smart_rcs_stream() {
  return ::krpc::Stream<MechJeb::SmartRCS>(this->_connection, this->_connection.build_call("MechJeb", "get_SmartRCS"));
}

inline ::krpc::Stream<MechJeb::TargetController> MechJeb::target_controller_stream() {
  return ::krpc::Stream<MechJeb::TargetController>(this->_connection, this->_connection.build_call("MechJeb", "get_TargetController"));
}

inline ::krpc::Stream<MechJeb::Translatron> MechJeb::translatron_stream() {
  return ::krpc::Stream<MechJeb::Translatron>(this->_connection, this->_connection.build_call("MechJeb", "get_Translatron"));
}

inline ::krpc::Stream<MechJeb::Utilities> MechJeb::utilities_stream() {
  return ::krpc::Stream<MechJeb::Utilities>(this->_connection, this->_connection.build_call("MechJeb", "get_Utilities"));
}

inline ::krpc::schema::ProcedureCall MechJeb::aircraft_approach_call() {
  return this->_connection.build_call("MechJeb", "get_AircraftApproach");
}

inline ::krpc::schema::ProcedureCall MechJeb::aircraft_autopilot_call() {
  return this->_connection.build_call("MechJeb", "get_AircraftAutopilot");
}

inline ::krpc::schema::ProcedureCall MechJeb::ascent_guidance_call() {
  return this->_connection.build_call("MechJeb", "get_AscentGuidance");
}

inline ::krpc::schema::ProcedureCall MechJeb::attitude_adjustment_call() {
  return this->_connection.build_call("MechJeb", "get_AttitudeAdjustment");
}

inline ::krpc::schema::ProcedureCall MechJeb::available_call() {
  return this->_connection.build_call("MechJeb", "get_Available");
}

inline ::krpc::schema::ProcedureCall MechJeb::docking_autopilot_call() {
  return this->_connection.build_call("MechJeb", "get_DockingAutopilot");
}

inline ::krpc::schema::ProcedureCall MechJeb::landing_guidance_call() {
  return this->_connection.build_call("MechJeb", "get_LandingGuidance");
}

inline ::krpc::schema::ProcedureCall MechJeb::maneuver_planner_call() {
  return this->_connection.build_call("MechJeb", "get_ManeuverPlanner");
}

inline ::krpc::schema::ProcedureCall MechJeb::ready_call() {
  return this->_connection.build_call("MechJeb", "get_Ready");
}

inline ::krpc::schema::ProcedureCall MechJeb::rendezvous_autopilot_call() {
  return this->_connection.build_call("MechJeb", "get_RendezvousAutopilot");
}

inline ::krpc::schema::ProcedureCall MechJeb::rover_autopilot_call() {
  return this->_connection.build_call("MechJeb", "get_RoverAutopilot");
}

inline ::krpc::schema::ProcedureCall MechJeb::smart_ass_call() {
  return this->_connection.build_call("MechJeb", "get_SmartASS");
}

inline ::krpc::schema::ProcedureCall MechJeb::smart_rcs_call() {
  return this->_connection.build_call("MechJeb", "get_SmartRCS");
}

inline ::krpc::schema::ProcedureCall MechJeb::target_controller_call() {
  return this->_connection.build_call("MechJeb", "get_TargetController");
}

inline ::krpc::schema::ProcedureCall MechJeb::translatron_call() {
  return this->_connection.build_call("MechJeb", "get_Translatron");
}

inline ::krpc::schema::ProcedureCall MechJeb::utilities_call() {
  return this->_connection.build_call("MechJeb", "get_Utilities");
}

inline ::krpc::schema::ProcedureCall MechJeb::aircraft_approach_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_AircraftApproach");
}

inline ::krpc::schema::ProcedureCall MechJeb::aircraft_autopilot_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_AircraftAutopilot");
}

inline ::krpc::schema::ProcedureCall MechJeb::ascent_guidance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_AscentGuidance");
}

inline ::krpc::schema::ProcedureCall MechJeb::attitude_adjustment_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_AttitudeAdjustment");
}

inline ::krpc::schema::ProcedureCall MechJeb::available_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_Available");
}

inline ::krpc::schema::ProcedureCall MechJeb::docking_autopilot_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_DockingAutopilot");
}

inline ::krpc::schema::ProcedureCall MechJeb::landing_guidance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_LandingGuidance");
}

inline ::krpc::schema::ProcedureCall MechJeb::maneuver_planner_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_ManeuverPlanner");
}

inline ::krpc::schema::ProcedureCall MechJeb::ready_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_Ready");
}

inline ::krpc::schema::ProcedureCall MechJeb::rendezvous_autopilot_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_RendezvousAutopilot");
}

inline ::krpc::schema::ProcedureCall MechJeb::rover_autopilot_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_RoverAutopilot");
}

inline ::krpc::schema::ProcedureCall MechJeb::smart_ass_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_SmartASS");
}

inline ::krpc::schema::ProcedureCall MechJeb::smart_rcs_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_SmartRCS");
}

inline ::krpc::schema::ProcedureCall MechJeb::target_controller_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_TargetController");
}

inline ::krpc::schema::ProcedureCall MechJeb::translatron_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_Translatron");
}

inline ::krpc::schema::ProcedureCall MechJeb::utilities_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "get_Utilities");
}

inline MechJeb::AircraftApproach::AircraftApproach():
  RemoteObject("MechJeb::AircraftApproach") {}

inline MechJeb::AircraftApproach::AircraftApproach(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::AircraftApproach", id) {}

inline void MechJeb::AircraftApproach::abort() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "AircraftApproach_Abort", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::AircraftApproach::autoland() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "AircraftApproach_Autoland", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftApproach::approach_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_ApproachSpeed", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftApproach::set_approach_speed(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftApproach_set_ApproachSpeed", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AircraftApproach::brake_as_soon_as_landed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_BrakeAsSoonAsLanded", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftApproach::set_brake_as_soon_as_landed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftApproach_set_BrakeAsSoonAsLanded", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftApproach::distance_to_runway() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_DistanceToRunway", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::AircraftApproach::enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_Enabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::AircraftApproach::engage_reverse_if_available() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_EngageReverseIfAvailable", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftApproach::set_engage_reverse_if_available(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftApproach_set_EngageReverseIfAvailable", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftApproach::glideslope() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_Glideslope", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftApproach::set_glideslope(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftApproach_set_Glideslope", _args, ::krpc::Connection::Returns::value);
}

inline std::string MechJeb::AircraftApproach::runway() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_Runway", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftApproach::set_runway(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftApproach_set_Runway", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<std::string> MechJeb::AircraftApproach::runways() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_Runways", _args, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::AircraftApproach::state() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_State", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::AircraftApproach::touchdown_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftApproach_get_TouchdownSpeed", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftApproach::set_touchdown_speed(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftApproach_set_TouchdownSpeed", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> MechJeb::AircraftApproach::abort_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_Abort", _args));
}

inline ::krpc::Stream<void> MechJeb::AircraftApproach::autoland_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_Autoland", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftApproach::approach_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_ApproachSpeed", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftApproach::brake_as_soon_as_landed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_BrakeAsSoonAsLanded", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftApproach::distance_to_runway_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_DistanceToRunway", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftApproach::enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_Enabled", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftApproach::engage_reverse_if_available_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_EngageReverseIfAvailable", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftApproach::glideslope_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_Glideslope", _args));
}

inline ::krpc::Stream<std::string> MechJeb::AircraftApproach::runway_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_Runway", _args));
}

inline ::krpc::Stream<std::vector<std::string>> MechJeb::AircraftApproach::runways_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_Runways", _args));
}

inline ::krpc::Stream<std::string> MechJeb::AircraftApproach::state_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_State", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftApproach::touchdown_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftApproach_get_TouchdownSpeed", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::abort_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_Abort", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::autoland_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_Autoland", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::approach_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_ApproachSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_approach_speed_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftApproach_set_ApproachSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::brake_as_soon_as_landed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_BrakeAsSoonAsLanded", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_brake_as_soon_as_landed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftApproach_set_BrakeAsSoonAsLanded", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::distance_to_runway_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_DistanceToRunway", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::engage_reverse_if_available_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_EngageReverseIfAvailable", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_engage_reverse_if_available_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftApproach_set_EngageReverseIfAvailable", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::glideslope_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_Glideslope", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_glideslope_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftApproach_set_Glideslope", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::runway_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_Runway", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_runway_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftApproach_set_Runway", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::runways_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_Runways", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::state_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_State", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::touchdown_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftApproach_get_TouchdownSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_touchdown_speed_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftApproach_set_TouchdownSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::abort_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_Abort");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::autoland_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_Autoland");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::approach_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_ApproachSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_approach_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_set_ApproachSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::brake_as_soon_as_landed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_BrakeAsSoonAsLanded");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_brake_as_soon_as_landed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_set_BrakeAsSoonAsLanded");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::distance_to_runway_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_DistanceToRunway");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::engage_reverse_if_available_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_EngageReverseIfAvailable");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_engage_reverse_if_available_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_set_EngageReverseIfAvailable");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::glideslope_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_Glideslope");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_glideslope_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_set_Glideslope");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::runway_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_Runway");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_runway_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_set_Runway");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::runways_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_Runways");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::state_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_State");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::touchdown_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_get_TouchdownSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftApproach::set_touchdown_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftApproach_set_TouchdownSpeed");
}

inline MechJeb::AircraftAutopilot::AircraftAutopilot():
  RemoteObject("MechJeb::AircraftAutopilot") {}

inline MechJeb::AircraftAutopilot::AircraftAutopilot(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::AircraftAutopilot", id) {}

inline double MechJeb::AircraftAutopilot::acc_kd() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_AccKd", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_acc_kd(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_AccKd", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::acc_ki() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_AccKi", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_acc_ki(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_AccKi", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::acc_kp() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_AccKp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_acc_kp(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_AccKp", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AircraftAutopilot::altitude_hold_enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_AltitudeHoldEnabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_altitude_hold_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_AltitudeHoldEnabled", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::altitude_target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_AltitudeTarget", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_altitude_target(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_AltitudeTarget", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::bank_angle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_BankAngle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_bank_angle(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_BankAngle", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AircraftAutopilot::enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_Enabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_Enabled", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AircraftAutopilot::heading_hold_enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_HeadingHoldEnabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_heading_hold_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_HeadingHoldEnabled", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::heading_target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_HeadingTarget", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_heading_target(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_HeadingTarget", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::pit_kd() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_PitKd", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_pit_kd(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_PitKd", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::pit_ki() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_PitKi", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_pit_ki(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_PitKi", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::pit_kp() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_PitKp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_pit_kp(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_PitKp", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::pitch_down_limit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_PitchDownLimit", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_pitch_down_limit(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_PitchDownLimit", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::pitch_up_limit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_PitchUpLimit", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_pitch_up_limit(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_PitchUpLimit", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::rol_kd() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_RolKd", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_rol_kd(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_RolKd", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::rol_ki() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_RolKi", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_rol_ki(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_RolKi", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::rol_kp() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_RolKp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_rol_kp(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_RolKp", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AircraftAutopilot::roll_hold_enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_RollHoldEnabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_roll_hold_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_RollHoldEnabled", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::roll_limit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_RollLimit", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_roll_limit(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_RollLimit", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::roll_target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_RollTarget", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_roll_target(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_RollTarget", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AircraftAutopilot::speed_hold_enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_SpeedHoldEnabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_speed_hold_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_SpeedHoldEnabled", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::speed_target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_SpeedTarget", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_speed_target(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_SpeedTarget", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AircraftAutopilot::vert_speed_hold_enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_VertSpeedHoldEnabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_vert_speed_hold_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_VertSpeedHoldEnabled", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::vert_speed_target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_VertSpeedTarget", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_vert_speed_target(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_VertSpeedTarget", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::yaw_kd() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_YawKd", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_yaw_kd(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_YawKd", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::yaw_ki() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_YawKi", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_yaw_ki(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_YawKi", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::yaw_kp() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_YawKp", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_yaw_kp(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_YawKp", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AircraftAutopilot::yaw_limit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AircraftAutopilot_get_YawLimit", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AircraftAutopilot::set_yaw_limit(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AircraftAutopilot_set_YawLimit", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::acc_kd_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AccKd", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::acc_ki_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AccKi", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::acc_kp_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AccKp", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftAutopilot::altitude_hold_enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AltitudeHoldEnabled", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::altitude_target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AltitudeTarget", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::bank_angle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_BankAngle", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftAutopilot::enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_Enabled", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftAutopilot::heading_hold_enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_HeadingHoldEnabled", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::heading_target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_HeadingTarget", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::pit_kd_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitKd", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::pit_ki_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitKi", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::pit_kp_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitKp", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::pitch_down_limit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitchDownLimit", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::pitch_up_limit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitchUpLimit", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::rol_kd_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RolKd", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::rol_ki_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RolKi", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::rol_kp_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RolKp", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftAutopilot::roll_hold_enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RollHoldEnabled", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::roll_limit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RollLimit", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::roll_target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RollTarget", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftAutopilot::speed_hold_enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_SpeedHoldEnabled", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::speed_target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_SpeedTarget", _args));
}

inline ::krpc::Stream<bool> MechJeb::AircraftAutopilot::vert_speed_hold_enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_VertSpeedHoldEnabled", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::vert_speed_target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_VertSpeedTarget", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::yaw_kd_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_YawKd", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::yaw_ki_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_YawKi", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::yaw_kp_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_YawKp", _args));
}

inline ::krpc::Stream<double> MechJeb::AircraftAutopilot::yaw_limit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AircraftAutopilot_get_YawLimit", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::acc_kd_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AccKd", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_acc_kd_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_AccKd", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::acc_ki_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AccKi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_acc_ki_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_AccKi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::acc_kp_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AccKp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_acc_kp_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_AccKp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::altitude_hold_enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AltitudeHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_altitude_hold_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_AltitudeHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::altitude_target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_AltitudeTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_altitude_target_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_AltitudeTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::bank_angle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_BankAngle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_bank_angle_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_BankAngle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::heading_hold_enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_HeadingHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_heading_hold_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_HeadingHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::heading_target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_HeadingTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_heading_target_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_HeadingTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pit_kd_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitKd", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pit_kd_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_PitKd", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pit_ki_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitKi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pit_ki_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_PitKi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pit_kp_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitKp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pit_kp_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_PitKp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pitch_down_limit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitchDownLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pitch_down_limit_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_PitchDownLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pitch_up_limit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_PitchUpLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pitch_up_limit_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_PitchUpLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::rol_kd_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RolKd", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_rol_kd_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_RolKd", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::rol_ki_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RolKi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_rol_ki_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_RolKi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::rol_kp_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RolKp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_rol_kp_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_RolKp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::roll_hold_enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RollHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_roll_hold_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_RollHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::roll_limit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RollLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_roll_limit_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_RollLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::roll_target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_RollTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_roll_target_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_RollTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::speed_hold_enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_SpeedHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_speed_hold_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_SpeedHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::speed_target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_SpeedTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_speed_target_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_SpeedTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::vert_speed_hold_enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_VertSpeedHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_vert_speed_hold_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_VertSpeedHoldEnabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::vert_speed_target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_VertSpeedTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_vert_speed_target_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_VertSpeedTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::yaw_kd_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_YawKd", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_yaw_kd_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_YawKd", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::yaw_ki_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_YawKi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_yaw_ki_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_YawKi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::yaw_kp_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_YawKp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_yaw_kp_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_YawKp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::yaw_limit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_get_YawLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_yaw_limit_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AircraftAutopilot_set_YawLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::acc_kd_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_AccKd");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_acc_kd_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_AccKd");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::acc_ki_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_AccKi");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_acc_ki_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_AccKi");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::acc_kp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_AccKp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_acc_kp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_AccKp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::altitude_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_AltitudeHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_altitude_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_AltitudeHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::altitude_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_AltitudeTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_altitude_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_AltitudeTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::bank_angle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_BankAngle");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_bank_angle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_BankAngle");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::heading_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_HeadingHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_heading_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_HeadingHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::heading_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_HeadingTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_heading_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_HeadingTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pit_kd_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_PitKd");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pit_kd_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_PitKd");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pit_ki_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_PitKi");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pit_ki_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_PitKi");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pit_kp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_PitKp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pit_kp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_PitKp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pitch_down_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_PitchDownLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pitch_down_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_PitchDownLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::pitch_up_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_PitchUpLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_pitch_up_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_PitchUpLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::rol_kd_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_RolKd");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_rol_kd_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_RolKd");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::rol_ki_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_RolKi");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_rol_ki_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_RolKi");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::rol_kp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_RolKp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_rol_kp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_RolKp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::roll_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_RollHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_roll_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_RollHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::roll_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_RollLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_roll_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_RollLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::roll_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_RollTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_roll_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_RollTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::speed_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_SpeedHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_speed_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_SpeedHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::speed_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_SpeedTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_speed_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_SpeedTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::vert_speed_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_VertSpeedHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_vert_speed_hold_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_VertSpeedHoldEnabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::vert_speed_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_VertSpeedTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_vert_speed_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_VertSpeedTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::yaw_kd_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_YawKd");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_yaw_kd_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_YawKd");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::yaw_ki_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_YawKi");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_yaw_ki_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_YawKi");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::yaw_kp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_YawKp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_yaw_kp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_YawKp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::yaw_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_get_YawLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::AircraftAutopilot::set_yaw_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AircraftAutopilot_set_YawLimit");
}

inline MechJeb::AscentGuidance::AscentGuidance():
  RemoteObject("MechJeb::AscentGuidance") {}

inline MechJeb::AscentGuidance::AscentGuidance(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::AscentGuidance", id) {}

inline void MechJeb::AscentGuidance::abort_timed_launch() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "AscentGuidance_AbortTimedLaunch", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::AscentGuidance::launch_to_lan() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "AscentGuidance_LaunchToLan", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::AscentGuidance::launch_to_match_lan() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "AscentGuidance_LaunchToMatchLan", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::AscentGuidance::launch_to_rendezvous() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "AscentGuidance_LaunchToRendezvous", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::AscentGuidance::launch_to_target_plane() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "AscentGuidance_LaunchToTargetPlane", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::AscentType MechJeb::AscentGuidance::ascent_type() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_AscentType", _args, ::krpc::Connection::Returns::value);
  MechJeb::AscentType _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_ascent_type(MechJeb::AscentType value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_AscentType", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentGuidance::attach_alt_flag() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_AttachAltFlag", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_attach_alt_flag(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_AttachAltFlag", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::ClassicPath MechJeb::AscentGuidance::classic_path() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_ClassicPath", _args, ::krpc::Connection::Returns::value);
  MechJeb::ClassicPath _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::AscentGuidance::desired_apoapsis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_DesiredApoapsis", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_desired_apoapsis(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_DesiredApoapsis", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentGuidance::desired_attach_alt() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_DesiredAttachAlt", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_desired_attach_alt(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_DesiredAttachAlt", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentGuidance::desired_fpa() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_DesiredFPA", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_desired_fpa(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_DesiredFPA", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentGuidance::desired_inclination() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_DesiredInclination", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_desired_inclination(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_DesiredInclination", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentGuidance::desired_lan() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_DesiredLan", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_desired_lan(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_DesiredLan", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentGuidance::desired_orbit_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_DesiredOrbitAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_desired_orbit_altitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_DesiredOrbitAltitude", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentGuidance::enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_Enabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_Enabled", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentGuidance::launch_lan_difference() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_LaunchLANDifference", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_launch_lan_difference(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_LaunchLANDifference", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::AscentLaunchMode MechJeb::AscentGuidance::launch_mode() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_LaunchMode", _args, ::krpc::Connection::Returns::value);
  MechJeb::AscentLaunchMode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::AscentGuidance::launch_phase_angle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_LaunchPhaseAngle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_launch_phase_angle(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_LaunchPhaseAngle", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentGuidance::override_warp_to_plane() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_OverrideWarpToPlane", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_override_warp_to_plane(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_OverrideWarpToPlane", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::PVGSettings MechJeb::AscentGuidance::pvg_settings() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_PVGSettings", _args, ::krpc::Connection::Returns::value);
  MechJeb::PVGSettings _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::AscentSettings MechJeb::AscentGuidance::settings() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_Settings", _args, ::krpc::Connection::Returns::value);
  MechJeb::AscentSettings _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::AscentGuidance::status() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_Status", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t MechJeb::AscentGuidance::warp_count_down() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentGuidance_get_WarpCountDown", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentGuidance::set_warp_count_down(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentGuidance_set_WarpCountDown", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> MechJeb::AscentGuidance::abort_timed_launch_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_AbortTimedLaunch", _args));
}

inline ::krpc::Stream<void> MechJeb::AscentGuidance::launch_to_lan_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_LaunchToLan", _args));
}

inline ::krpc::Stream<void> MechJeb::AscentGuidance::launch_to_match_lan_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_LaunchToMatchLan", _args));
}

inline ::krpc::Stream<void> MechJeb::AscentGuidance::launch_to_rendezvous_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_LaunchToRendezvous", _args));
}

inline ::krpc::Stream<void> MechJeb::AscentGuidance::launch_to_target_plane_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_LaunchToTargetPlane", _args));
}

inline ::krpc::Stream<MechJeb::AscentType> MechJeb::AscentGuidance::ascent_type_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::AscentType>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_AscentType", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentGuidance::attach_alt_flag_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_AttachAltFlag", _args));
}

inline ::krpc::Stream<MechJeb::ClassicPath> MechJeb::AscentGuidance::classic_path_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::ClassicPath>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_ClassicPath", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentGuidance::desired_apoapsis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredApoapsis", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentGuidance::desired_attach_alt_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredAttachAlt", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentGuidance::desired_fpa_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredFPA", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentGuidance::desired_inclination_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredInclination", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentGuidance::desired_lan_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredLan", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentGuidance::desired_orbit_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredOrbitAltitude", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentGuidance::enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_Enabled", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentGuidance::launch_lan_difference_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_LaunchLANDifference", _args));
}

inline ::krpc::Stream<MechJeb::AscentLaunchMode> MechJeb::AscentGuidance::launch_mode_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::AscentLaunchMode>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_LaunchMode", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentGuidance::launch_phase_angle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_LaunchPhaseAngle", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentGuidance::override_warp_to_plane_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_OverrideWarpToPlane", _args));
}

inline ::krpc::Stream<MechJeb::PVGSettings> MechJeb::AscentGuidance::pvg_settings_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::PVGSettings>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_PVGSettings", _args));
}

inline ::krpc::Stream<MechJeb::AscentSettings> MechJeb::AscentGuidance::settings_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::AscentSettings>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_Settings", _args));
}

inline ::krpc::Stream<std::string> MechJeb::AscentGuidance::status_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_Status", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::AscentGuidance::warp_count_down_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "AscentGuidance_get_WarpCountDown", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::abort_timed_launch_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_AbortTimedLaunch", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_to_lan_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_LaunchToLan", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_to_match_lan_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_LaunchToMatchLan", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_to_rendezvous_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_LaunchToRendezvous", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_to_target_plane_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_LaunchToTargetPlane", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::ascent_type_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_AscentType", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_ascent_type_call(MechJeb::AscentType value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_AscentType", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::attach_alt_flag_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_AttachAltFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_attach_alt_flag_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_AttachAltFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::classic_path_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_ClassicPath", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_apoapsis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredApoapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_apoapsis_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_DesiredApoapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_attach_alt_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredAttachAlt", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_attach_alt_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_DesiredAttachAlt", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_fpa_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredFPA", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_fpa_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_DesiredFPA", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_inclination_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredInclination", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_inclination_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_DesiredInclination", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_lan_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredLan", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_lan_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_DesiredLan", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_orbit_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_DesiredOrbitAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_orbit_altitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_DesiredOrbitAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_lan_difference_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_LaunchLANDifference", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_launch_lan_difference_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_LaunchLANDifference", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_mode_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_LaunchMode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_phase_angle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_LaunchPhaseAngle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_launch_phase_angle_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_LaunchPhaseAngle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::override_warp_to_plane_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_OverrideWarpToPlane", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_override_warp_to_plane_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_OverrideWarpToPlane", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::pvg_settings_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_PVGSettings", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::settings_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_Settings", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::status_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_Status", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::warp_count_down_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentGuidance_get_WarpCountDown", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_warp_count_down_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentGuidance_set_WarpCountDown", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::abort_timed_launch_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_AbortTimedLaunch");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_to_lan_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_LaunchToLan");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_to_match_lan_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_LaunchToMatchLan");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_to_rendezvous_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_LaunchToRendezvous");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_to_target_plane_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_LaunchToTargetPlane");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::ascent_type_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_AscentType");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_ascent_type_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_AscentType");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::attach_alt_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_AttachAltFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_attach_alt_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_AttachAltFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::classic_path_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_ClassicPath");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_apoapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_DesiredApoapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_apoapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_DesiredApoapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_attach_alt_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_DesiredAttachAlt");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_attach_alt_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_DesiredAttachAlt");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_fpa_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_DesiredFPA");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_fpa_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_DesiredFPA");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_inclination_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_DesiredInclination");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_inclination_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_DesiredInclination");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_lan_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_DesiredLan");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_lan_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_DesiredLan");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::desired_orbit_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_DesiredOrbitAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_desired_orbit_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_DesiredOrbitAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_lan_difference_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_LaunchLANDifference");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_launch_lan_difference_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_LaunchLANDifference");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_LaunchMode");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::launch_phase_angle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_LaunchPhaseAngle");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_launch_phase_angle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_LaunchPhaseAngle");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::override_warp_to_plane_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_OverrideWarpToPlane");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_override_warp_to_plane_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_OverrideWarpToPlane");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::pvg_settings_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_PVGSettings");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::settings_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_Settings");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::status_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_Status");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::warp_count_down_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_get_WarpCountDown");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentGuidance::set_warp_count_down_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentGuidance_set_WarpCountDown");
}

inline MechJeb::AscentSettings::AscentSettings():
  RemoteObject("MechJeb::AscentSettings") {}

inline MechJeb::AscentSettings::AscentSettings(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::AscentSettings", id) {}

inline double MechJeb::AscentSettings::angle_of_attack_limit_fadeout_pressure() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_AngleOfAttackLimitFadeoutPressure", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_angle_of_attack_limit_fadeout_pressure(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_AngleOfAttackLimitFadeoutPressure", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentSettings::auto_deploy_antennas() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_AutoDeployAntennas", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_auto_deploy_antennas(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_AutoDeployAntennas", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentSettings::autodeploy_solar_panels() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_AutodeploySolarPanels", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_autodeploy_solar_panels(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_AutodeploySolarPanels", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentSettings::autostage() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_Autostage", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_autostage(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_Autostage", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentSettings::autowarp() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_Autowarp", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_autowarp(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_Autowarp", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentSettings::corrective_steering() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_CorrectiveSteering", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_corrective_steering(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_CorrectiveSteering", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentSettings::corrective_steering_gain() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_CorrectiveSteeringGain", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_corrective_steering_gain(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_CorrectiveSteeringGain", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentSettings::current_max_angle_of_attack() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_CurrentMaxAngleOfAttack", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::AscentSettings::force_roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_ForceRoll", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_force_roll(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_ForceRoll", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentSettings::limit_angle_of_attack() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_LimitAngleOfAttack", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_limit_angle_of_attack(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_LimitAngleOfAttack", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentSettings::limiting_angle_of_attack() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_LimitingAngleOfAttack", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::AscentSettings::max_angle_of_attack() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_MaxAngleOfAttack", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_max_angle_of_attack(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_MaxAngleOfAttack", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentSettings::roll_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_RollAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_roll_altitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_RollAltitude", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AscentSettings::skip_circularization() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_SkipCircularization", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_skip_circularization(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_SkipCircularization", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::Autostaging MechJeb::AscentSettings::staging() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_Staging", _args, ::krpc::Connection::Returns::value);
  MechJeb::Autostaging _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::ThrustLimiter MechJeb::AscentSettings::thrust() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_Thrust", _args, ::krpc::Connection::Returns::value);
  MechJeb::ThrustLimiter _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::AscentSettings::turn_roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_TurnRoll", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_turn_roll(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_TurnRoll", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::AscentSettings::vertical_roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AscentSettings_get_VerticalRoll", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AscentSettings::set_vertical_roll(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AscentSettings_set_VerticalRoll", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<double> MechJeb::AscentSettings::angle_of_attack_limit_fadeout_pressure_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_AngleOfAttackLimitFadeoutPressure", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::auto_deploy_antennas_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_AutoDeployAntennas", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::autodeploy_solar_panels_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_AutodeploySolarPanels", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::autostage_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_Autostage", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::autowarp_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_Autowarp", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::corrective_steering_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_CorrectiveSteering", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentSettings::corrective_steering_gain_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_CorrectiveSteeringGain", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentSettings::current_max_angle_of_attack_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_CurrentMaxAngleOfAttack", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::force_roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_ForceRoll", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::limit_angle_of_attack_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_LimitAngleOfAttack", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::limiting_angle_of_attack_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_LimitingAngleOfAttack", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentSettings::max_angle_of_attack_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_MaxAngleOfAttack", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentSettings::roll_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_RollAltitude", _args));
}

inline ::krpc::Stream<bool> MechJeb::AscentSettings::skip_circularization_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_SkipCircularization", _args));
}

inline ::krpc::Stream<MechJeb::Autostaging> MechJeb::AscentSettings::staging_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::Autostaging>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_Staging", _args));
}

inline ::krpc::Stream<MechJeb::ThrustLimiter> MechJeb::AscentSettings::thrust_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::ThrustLimiter>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_Thrust", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentSettings::turn_roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_TurnRoll", _args));
}

inline ::krpc::Stream<double> MechJeb::AscentSettings::vertical_roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "AscentSettings_get_VerticalRoll", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::angle_of_attack_limit_fadeout_pressure_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_AngleOfAttackLimitFadeoutPressure", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_angle_of_attack_limit_fadeout_pressure_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_AngleOfAttackLimitFadeoutPressure", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::auto_deploy_antennas_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_AutoDeployAntennas", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_auto_deploy_antennas_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_AutoDeployAntennas", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::autodeploy_solar_panels_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_AutodeploySolarPanels", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_autodeploy_solar_panels_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_AutodeploySolarPanels", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::autostage_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_Autostage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_autostage_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_Autostage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::autowarp_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_Autowarp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_autowarp_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_Autowarp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::corrective_steering_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_CorrectiveSteering", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_corrective_steering_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_CorrectiveSteering", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::corrective_steering_gain_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_CorrectiveSteeringGain", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_corrective_steering_gain_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_CorrectiveSteeringGain", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::current_max_angle_of_attack_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_CurrentMaxAngleOfAttack", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::force_roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_ForceRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_force_roll_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_ForceRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::limit_angle_of_attack_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_LimitAngleOfAttack", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_limit_angle_of_attack_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_LimitAngleOfAttack", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::limiting_angle_of_attack_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_LimitingAngleOfAttack", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::max_angle_of_attack_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_MaxAngleOfAttack", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_max_angle_of_attack_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_MaxAngleOfAttack", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::roll_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_RollAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_roll_altitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_RollAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::skip_circularization_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_SkipCircularization", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_skip_circularization_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_SkipCircularization", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::staging_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_Staging", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::thrust_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_Thrust", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::turn_roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_TurnRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_turn_roll_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_TurnRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::vertical_roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AscentSettings_get_VerticalRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_vertical_roll_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AscentSettings_set_VerticalRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::angle_of_attack_limit_fadeout_pressure_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_AngleOfAttackLimitFadeoutPressure");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_angle_of_attack_limit_fadeout_pressure_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_AngleOfAttackLimitFadeoutPressure");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::auto_deploy_antennas_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_AutoDeployAntennas");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_auto_deploy_antennas_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_AutoDeployAntennas");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::autodeploy_solar_panels_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_AutodeploySolarPanels");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_autodeploy_solar_panels_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_AutodeploySolarPanels");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::autostage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_Autostage");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_autostage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_Autostage");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::autowarp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_Autowarp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_autowarp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_Autowarp");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::corrective_steering_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_CorrectiveSteering");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_corrective_steering_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_CorrectiveSteering");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::corrective_steering_gain_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_CorrectiveSteeringGain");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_corrective_steering_gain_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_CorrectiveSteeringGain");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::current_max_angle_of_attack_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_CurrentMaxAngleOfAttack");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::force_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_ForceRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_force_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_ForceRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::limit_angle_of_attack_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_LimitAngleOfAttack");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_limit_angle_of_attack_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_LimitAngleOfAttack");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::limiting_angle_of_attack_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_LimitingAngleOfAttack");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::max_angle_of_attack_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_MaxAngleOfAttack");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_max_angle_of_attack_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_MaxAngleOfAttack");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::roll_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_RollAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_roll_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_RollAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::skip_circularization_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_SkipCircularization");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_skip_circularization_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_SkipCircularization");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::staging_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_Staging");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::thrust_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_Thrust");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::turn_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_TurnRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_turn_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_TurnRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::vertical_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_get_VerticalRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::AscentSettings::set_vertical_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AscentSettings_set_VerticalRoll");
}

inline MechJeb::AttitudeAdjustment::AttitudeAdjustment():
  RemoteObject("MechJeb::AttitudeAdjustment") {}

inline MechJeb::AttitudeAdjustment::AttitudeAdjustment(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::AttitudeAdjustment", id) {}

inline MechJeb::AttitudeController MechJeb::AttitudeAdjustment::controller() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AttitudeAdjustment_get_Controller", _args, ::krpc::Connection::Returns::value);
  MechJeb::AttitudeController _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AttitudeAdjustment::set_controller(MechJeb::AttitudeController value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AttitudeAdjustment_set_Controller", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::AttitudeAdjustment::rcs_auto() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "AttitudeAdjustment_get_RCSAuto", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::AttitudeAdjustment::set_rcs_auto(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "AttitudeAdjustment_set_RCSAuto", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<MechJeb::AttitudeController> MechJeb::AttitudeAdjustment::controller_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::AttitudeController>(this->_connection, this->_connection.build_call("MechJeb", "AttitudeAdjustment_get_Controller", _args));
}

inline ::krpc::Stream<bool> MechJeb::AttitudeAdjustment::rcs_auto_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "AttitudeAdjustment_get_RCSAuto", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::AttitudeAdjustment::controller_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AttitudeAdjustment_get_Controller", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AttitudeAdjustment::set_controller_call(MechJeb::AttitudeController value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AttitudeAdjustment_set_Controller", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AttitudeAdjustment::rcs_auto_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "AttitudeAdjustment_get_RCSAuto", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AttitudeAdjustment::set_rcs_auto_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "AttitudeAdjustment_set_RCSAuto", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::AttitudeAdjustment::controller_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AttitudeAdjustment_get_Controller");
}

inline ::krpc::schema::ProcedureCall MechJeb::AttitudeAdjustment::set_controller_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AttitudeAdjustment_set_Controller");
}

inline ::krpc::schema::ProcedureCall MechJeb::AttitudeAdjustment::rcs_auto_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AttitudeAdjustment_get_RCSAuto");
}

inline ::krpc::schema::ProcedureCall MechJeb::AttitudeAdjustment::set_rcs_auto_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "AttitudeAdjustment_set_RCSAuto");
}

inline MechJeb::Autostaging::Autostaging():
  RemoteObject("MechJeb::Autostaging") {}

inline MechJeb::Autostaging::Autostaging(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::Autostaging", id) {}

inline void MechJeb::Autostaging::autostage_once() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "Autostaging_AutostageOnce", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::Autostaging::autostage_limit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_AutostageLimit", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_autostage_limit(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_AutostageLimit", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::Autostaging::autostage_post_delay() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_AutostagePostDelay", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_autostage_post_delay(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_AutostagePostDelay", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::Autostaging::autostage_pre_delay() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_AutostagePreDelay", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_autostage_pre_delay(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_AutostagePreDelay", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::Autostaging::autostaging_once() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_AutostagingOnce", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::Autostaging::clamp_auto_stage_thrust_pct() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_ClampAutoStageThrustPct", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_clamp_auto_stage_thrust_pct(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_ClampAutoStageThrustPct", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::Autostaging::enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_Enabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_Enabled", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::Autostaging::fairing_max_aerothermal_flux() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_FairingMaxAerothermalFlux", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_fairing_max_aerothermal_flux(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_FairingMaxAerothermalFlux", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::Autostaging::fairing_max_dynamic_pressure() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_FairingMaxDynamicPressure", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_fairing_max_dynamic_pressure(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_FairingMaxDynamicPressure", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::Autostaging::fairing_min_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_FairingMinAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_fairing_min_altitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_FairingMinAltitude", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::Autostaging::hot_staging() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_HotStaging", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_hot_staging(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_HotStaging", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::Autostaging::hot_staging_lead_time() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Autostaging_get_HotStagingLeadTime", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Autostaging::set_hot_staging_lead_time(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Autostaging_set_HotStagingLeadTime", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> MechJeb::Autostaging::autostage_once_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_AutostageOnce", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::Autostaging::autostage_limit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_AutostageLimit", _args));
}

inline ::krpc::Stream<double> MechJeb::Autostaging::autostage_post_delay_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_AutostagePostDelay", _args));
}

inline ::krpc::Stream<double> MechJeb::Autostaging::autostage_pre_delay_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_AutostagePreDelay", _args));
}

inline ::krpc::Stream<bool> MechJeb::Autostaging::autostaging_once_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_AutostagingOnce", _args));
}

inline ::krpc::Stream<double> MechJeb::Autostaging::clamp_auto_stage_thrust_pct_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_ClampAutoStageThrustPct", _args));
}

inline ::krpc::Stream<bool> MechJeb::Autostaging::enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_Enabled", _args));
}

inline ::krpc::Stream<double> MechJeb::Autostaging::fairing_max_aerothermal_flux_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_FairingMaxAerothermalFlux", _args));
}

inline ::krpc::Stream<double> MechJeb::Autostaging::fairing_max_dynamic_pressure_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_FairingMaxDynamicPressure", _args));
}

inline ::krpc::Stream<double> MechJeb::Autostaging::fairing_min_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_FairingMinAltitude", _args));
}

inline ::krpc::Stream<bool> MechJeb::Autostaging::hot_staging_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_HotStaging", _args));
}

inline ::krpc::Stream<double> MechJeb::Autostaging::hot_staging_lead_time_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "Autostaging_get_HotStagingLeadTime", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostage_once_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_AutostageOnce", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostage_limit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_AutostageLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_autostage_limit_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_AutostageLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostage_post_delay_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_AutostagePostDelay", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_autostage_post_delay_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_AutostagePostDelay", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostage_pre_delay_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_AutostagePreDelay", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_autostage_pre_delay_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_AutostagePreDelay", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostaging_once_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_AutostagingOnce", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::clamp_auto_stage_thrust_pct_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_ClampAutoStageThrustPct", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_clamp_auto_stage_thrust_pct_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_ClampAutoStageThrustPct", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::fairing_max_aerothermal_flux_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_FairingMaxAerothermalFlux", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_fairing_max_aerothermal_flux_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_FairingMaxAerothermalFlux", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::fairing_max_dynamic_pressure_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_FairingMaxDynamicPressure", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_fairing_max_dynamic_pressure_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_FairingMaxDynamicPressure", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::fairing_min_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_FairingMinAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_fairing_min_altitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_FairingMinAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::hot_staging_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_HotStaging", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_hot_staging_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_HotStaging", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::hot_staging_lead_time_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Autostaging_get_HotStagingLeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_hot_staging_lead_time_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Autostaging_set_HotStagingLeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostage_once_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_AutostageOnce");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostage_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_AutostageLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_autostage_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_AutostageLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostage_post_delay_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_AutostagePostDelay");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_autostage_post_delay_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_AutostagePostDelay");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostage_pre_delay_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_AutostagePreDelay");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_autostage_pre_delay_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_AutostagePreDelay");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::autostaging_once_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_AutostagingOnce");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::clamp_auto_stage_thrust_pct_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_ClampAutoStageThrustPct");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_clamp_auto_stage_thrust_pct_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_ClampAutoStageThrustPct");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::fairing_max_aerothermal_flux_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_FairingMaxAerothermalFlux");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_fairing_max_aerothermal_flux_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_FairingMaxAerothermalFlux");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::fairing_max_dynamic_pressure_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_FairingMaxDynamicPressure");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_fairing_max_dynamic_pressure_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_FairingMaxDynamicPressure");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::fairing_min_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_FairingMinAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_fairing_min_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_FairingMinAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::hot_staging_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_HotStaging");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_hot_staging_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_HotStaging");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::hot_staging_lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_get_HotStagingLeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::Autostaging::set_hot_staging_lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Autostaging_set_HotStagingLeadTime");
}

inline MechJeb::ClassicPath::ClassicPath():
  RemoteObject("MechJeb::ClassicPath") {}

inline MechJeb::ClassicPath::ClassicPath(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::ClassicPath", id) {}

inline bool MechJeb::ClassicPath::auto_path() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_AutoPath", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ClassicPath::set_auto_path(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ClassicPath_set_AutoPath", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ClassicPath::auto_turn_end_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_AutoTurnEndAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float MechJeb::ClassicPath::auto_turn_percent() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_AutoTurnPercent", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ClassicPath::set_auto_turn_percent(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ClassicPath_set_AutoTurnPercent", _args, ::krpc::Connection::Returns::value);
}

inline float MechJeb::ClassicPath::auto_turn_speed_factor() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_AutoTurnSpeedFactor", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ClassicPath::set_auto_turn_speed_factor(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ClassicPath_set_AutoTurnSpeedFactor", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ClassicPath::auto_turn_start_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_AutoTurnStartAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::ClassicPath::auto_turn_start_velocity() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_AutoTurnStartVelocity", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::ClassicPath::turn_end_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_TurnEndAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ClassicPath::set_turn_end_altitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ClassicPath_set_TurnEndAltitude", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ClassicPath::turn_end_angle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_TurnEndAngle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ClassicPath::set_turn_end_angle(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ClassicPath_set_TurnEndAngle", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ClassicPath::turn_shape_exponent() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_TurnShapeExponent", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ClassicPath::set_turn_shape_exponent(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ClassicPath_set_TurnShapeExponent", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ClassicPath::turn_start_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_TurnStartAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ClassicPath::set_turn_start_altitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ClassicPath_set_TurnStartAltitude", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ClassicPath::turn_start_velocity() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ClassicPath_get_TurnStartVelocity", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ClassicPath::set_turn_start_velocity(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ClassicPath_set_TurnStartVelocity", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<bool> MechJeb::ClassicPath::auto_path_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_AutoPath", _args));
}

inline ::krpc::Stream<double> MechJeb::ClassicPath::auto_turn_end_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnEndAltitude", _args));
}

inline ::krpc::Stream<float> MechJeb::ClassicPath::auto_turn_percent_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnPercent", _args));
}

inline ::krpc::Stream<float> MechJeb::ClassicPath::auto_turn_speed_factor_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnSpeedFactor", _args));
}

inline ::krpc::Stream<double> MechJeb::ClassicPath::auto_turn_start_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnStartAltitude", _args));
}

inline ::krpc::Stream<double> MechJeb::ClassicPath::auto_turn_start_velocity_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnStartVelocity", _args));
}

inline ::krpc::Stream<double> MechJeb::ClassicPath::turn_end_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_TurnEndAltitude", _args));
}

inline ::krpc::Stream<double> MechJeb::ClassicPath::turn_end_angle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_TurnEndAngle", _args));
}

inline ::krpc::Stream<double> MechJeb::ClassicPath::turn_shape_exponent_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_TurnShapeExponent", _args));
}

inline ::krpc::Stream<double> MechJeb::ClassicPath::turn_start_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_TurnStartAltitude", _args));
}

inline ::krpc::Stream<double> MechJeb::ClassicPath::turn_start_velocity_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ClassicPath_get_TurnStartVelocity", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_path_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_AutoPath", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_auto_path_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ClassicPath_set_AutoPath", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_end_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnEndAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_percent_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnPercent", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_auto_turn_percent_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ClassicPath_set_AutoTurnPercent", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_speed_factor_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnSpeedFactor", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_auto_turn_speed_factor_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ClassicPath_set_AutoTurnSpeedFactor", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_start_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnStartAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_start_velocity_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_AutoTurnStartVelocity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_end_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_TurnEndAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_end_altitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ClassicPath_set_TurnEndAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_end_angle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_TurnEndAngle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_end_angle_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ClassicPath_set_TurnEndAngle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_shape_exponent_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_TurnShapeExponent", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_shape_exponent_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ClassicPath_set_TurnShapeExponent", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_start_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_TurnStartAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_start_altitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ClassicPath_set_TurnStartAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_start_velocity_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ClassicPath_get_TurnStartVelocity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_start_velocity_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ClassicPath_set_TurnStartVelocity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_path_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_AutoPath");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_auto_path_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_set_AutoPath");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_end_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_AutoTurnEndAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_percent_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_AutoTurnPercent");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_auto_turn_percent_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_set_AutoTurnPercent");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_speed_factor_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_AutoTurnSpeedFactor");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_auto_turn_speed_factor_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_set_AutoTurnSpeedFactor");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_start_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_AutoTurnStartAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::auto_turn_start_velocity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_AutoTurnStartVelocity");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_end_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_TurnEndAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_end_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_set_TurnEndAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_end_angle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_TurnEndAngle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_end_angle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_set_TurnEndAngle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_shape_exponent_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_TurnShapeExponent");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_shape_exponent_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_set_TurnShapeExponent");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_start_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_TurnStartAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_start_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_set_TurnStartAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::turn_start_velocity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_get_TurnStartVelocity");
}

inline ::krpc::schema::ProcedureCall MechJeb::ClassicPath::set_turn_start_velocity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ClassicPath_set_TurnStartVelocity");
}

inline MechJeb::DeployableController::DeployableController():
  RemoteObject("MechJeb::DeployableController") {}

inline MechJeb::DeployableController::DeployableController(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::DeployableController", id) {}

inline bool MechJeb::DeployableController::all_retracted() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DeployableController_AllRetracted", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DeployableController::extend_all() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "DeployableController_ExtendAll", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::DeployableController::retract_all() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "DeployableController_RetractAll", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::DeployableController::auto_deploy() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DeployableController_get_AutoDeploy", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DeployableController::set_auto_deploy(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DeployableController_set_AutoDeploy", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<bool> MechJeb::DeployableController::all_retracted_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "DeployableController_AllRetracted", _args));
}

inline ::krpc::Stream<void> MechJeb::DeployableController::extend_all_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "DeployableController_ExtendAll", _args));
}

inline ::krpc::Stream<void> MechJeb::DeployableController::retract_all_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "DeployableController_RetractAll", _args));
}

inline ::krpc::Stream<bool> MechJeb::DeployableController::auto_deploy_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "DeployableController_get_AutoDeploy", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::all_retracted_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DeployableController_AllRetracted", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::extend_all_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DeployableController_ExtendAll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::retract_all_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DeployableController_RetractAll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::auto_deploy_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DeployableController_get_AutoDeploy", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::set_auto_deploy_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DeployableController_set_AutoDeploy", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::all_retracted_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DeployableController_AllRetracted");
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::extend_all_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DeployableController_ExtendAll");
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::retract_all_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DeployableController_RetractAll");
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::auto_deploy_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DeployableController_get_AutoDeploy");
}

inline ::krpc::schema::ProcedureCall MechJeb::DeployableController::set_auto_deploy_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DeployableController_set_AutoDeploy");
}

inline MechJeb::DockingAutopilot::DockingAutopilot():
  RemoteObject("MechJeb::DockingAutopilot") {}

inline MechJeb::DockingAutopilot::DockingAutopilot(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::DockingAutopilot", id) {}

inline bool MechJeb::DockingAutopilot::enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_Enabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DockingAutopilot::set_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DockingAutopilot_set_Enabled", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::DockingAutopilot::force_roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_ForceRoll", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DockingAutopilot::set_force_roll(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DockingAutopilot_set_ForceRoll", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::DockingAutopilot::override_safe_distance() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_OverrideSafeDistance", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DockingAutopilot::set_override_safe_distance(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DockingAutopilot_set_OverrideSafeDistance", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::DockingAutopilot::override_target_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_OverrideTargetSize", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DockingAutopilot::set_override_target_size(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DockingAutopilot_set_OverrideTargetSize", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::DockingAutopilot::overriden_safe_distance() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_OverridenSafeDistance", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DockingAutopilot::set_overriden_safe_distance(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DockingAutopilot_set_OverridenSafeDistance", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::DockingAutopilot::overriden_target_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_OverridenTargetSize", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DockingAutopilot::set_overriden_target_size(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DockingAutopilot_set_OverridenTargetSize", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::DockingAutopilot::roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_Roll", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DockingAutopilot::set_roll(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DockingAutopilot_set_Roll", _args, ::krpc::Connection::Returns::value);
}

inline float MechJeb::DockingAutopilot::safe_distance() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_SafeDistance", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::DockingAutopilot::speed_limit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_SpeedLimit", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::DockingAutopilot::set_speed_limit(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "DockingAutopilot_set_SpeedLimit", _args, ::krpc::Connection::Returns::value);
}

inline std::string MechJeb::DockingAutopilot::status() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_Status", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float MechJeb::DockingAutopilot::target_size() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "DockingAutopilot_get_TargetSize", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<bool> MechJeb::DockingAutopilot::enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_Enabled", _args));
}

inline ::krpc::Stream<bool> MechJeb::DockingAutopilot::force_roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_ForceRoll", _args));
}

inline ::krpc::Stream<bool> MechJeb::DockingAutopilot::override_safe_distance_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_OverrideSafeDistance", _args));
}

inline ::krpc::Stream<bool> MechJeb::DockingAutopilot::override_target_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_OverrideTargetSize", _args));
}

inline ::krpc::Stream<double> MechJeb::DockingAutopilot::overriden_safe_distance_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_OverridenSafeDistance", _args));
}

inline ::krpc::Stream<double> MechJeb::DockingAutopilot::overriden_target_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_OverridenTargetSize", _args));
}

inline ::krpc::Stream<double> MechJeb::DockingAutopilot::roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_Roll", _args));
}

inline ::krpc::Stream<float> MechJeb::DockingAutopilot::safe_distance_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_SafeDistance", _args));
}

inline ::krpc::Stream<double> MechJeb::DockingAutopilot::speed_limit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_SpeedLimit", _args));
}

inline ::krpc::Stream<std::string> MechJeb::DockingAutopilot::status_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_Status", _args));
}

inline ::krpc::Stream<float> MechJeb::DockingAutopilot::target_size_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("MechJeb", "DockingAutopilot_get_TargetSize", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_set_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::force_roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_ForceRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_force_roll_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_set_ForceRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::override_safe_distance_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_OverrideSafeDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_override_safe_distance_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_set_OverrideSafeDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::override_target_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_OverrideTargetSize", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_override_target_size_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_set_OverrideTargetSize", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::overriden_safe_distance_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_OverridenSafeDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_overriden_safe_distance_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_set_OverridenSafeDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::overriden_target_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_OverridenTargetSize", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_overriden_target_size_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_set_OverridenTargetSize", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_Roll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_roll_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_set_Roll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::safe_distance_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_SafeDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::speed_limit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_SpeedLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_speed_limit_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_set_SpeedLimit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::status_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_Status", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::target_size_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "DockingAutopilot_get_TargetSize", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_set_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::force_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_ForceRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_force_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_set_ForceRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::override_safe_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_OverrideSafeDistance");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_override_safe_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_set_OverrideSafeDistance");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::override_target_size_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_OverrideTargetSize");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_override_target_size_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_set_OverrideTargetSize");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::overriden_safe_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_OverridenSafeDistance");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_overriden_safe_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_set_OverridenSafeDistance");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::overriden_target_size_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_OverridenTargetSize");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_overriden_target_size_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_set_OverridenTargetSize");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_Roll");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_set_Roll");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::safe_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_SafeDistance");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::speed_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_SpeedLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::set_speed_limit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_set_SpeedLimit");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::status_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_Status");
}

inline ::krpc::schema::ProcedureCall MechJeb::DockingAutopilot::target_size_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "DockingAutopilot_get_TargetSize");
}

inline MechJeb::LandingGuidance::LandingGuidance():
  RemoteObject("MechJeb::LandingGuidance") {}

inline MechJeb::LandingGuidance::LandingGuidance(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::LandingGuidance", id) {}

inline void MechJeb::LandingGuidance::abort_autoland() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "LandingGuidance_AbortAutoland", _args, ::krpc::Connection::Returns::value);
}

inline std::tuple<double, double, double> MechJeb::LandingGuidance::get_target_position() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_GetTargetPosition", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::LandingGuidance::get_target_string() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_GetTargetString", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::land_at_target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "LandingGuidance_LandAtTarget", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::LandingGuidance::land_somewhere() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "LandingGuidance_LandSomewhere", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::LandingGuidance::pick_target_on_map() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "LandingGuidance_PickTargetOnMap", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::LandingGuidance::set_target(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  this->_connection.invoke("MechJeb", "LandingGuidance_SetTarget", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::LandingGuidance::autowarp() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_Autowarp", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::set_autowarp(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "LandingGuidance_set_Autowarp", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::LandingGuidance::deploy_chutes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_DeployChutes", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::set_deploy_chutes(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "LandingGuidance_set_DeployChutes", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::LandingGuidance::deploy_gears() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_DeployGears", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::set_deploy_gears(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "LandingGuidance_set_DeployGears", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::LandingGuidance::enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_Enabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::set_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "LandingGuidance_set_Enabled", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::LandingGuidance::limit_chutes_stage() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_LimitChutesStage", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::set_limit_chutes_stage(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "LandingGuidance_set_LimitChutesStage", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::LandingGuidance::limit_gears_stage() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_LimitGearsStage", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::set_limit_gears_stage(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "LandingGuidance_set_LimitGearsStage", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::LandingGuidance::rcs_adjustment() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_RCSAdjustment", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::set_rcs_adjustment(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "LandingGuidance_set_RCSAdjustment", _args, ::krpc::Connection::Returns::value);
}

inline std::string MechJeb::LandingGuidance::status() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_Status", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::LandingGuidance::touchdown_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "LandingGuidance_get_TouchdownSpeed", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::LandingGuidance::set_touchdown_speed(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "LandingGuidance_set_TouchdownSpeed", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> MechJeb::LandingGuidance::abort_autoland_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_AbortAutoland", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> MechJeb::LandingGuidance::get_target_position_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_GetTargetPosition", _args));
}

inline ::krpc::Stream<std::string> MechJeb::LandingGuidance::get_target_string_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_GetTargetString", _args));
}

inline ::krpc::Stream<void> MechJeb::LandingGuidance::land_at_target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_LandAtTarget", _args));
}

inline ::krpc::Stream<void> MechJeb::LandingGuidance::land_somewhere_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_LandSomewhere", _args));
}

inline ::krpc::Stream<void> MechJeb::LandingGuidance::pick_target_on_map_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_PickTargetOnMap", _args));
}

inline ::krpc::Stream<void> MechJeb::LandingGuidance::set_target_stream(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_SetTarget", _args));
}

inline ::krpc::Stream<bool> MechJeb::LandingGuidance::autowarp_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_Autowarp", _args));
}

inline ::krpc::Stream<bool> MechJeb::LandingGuidance::deploy_chutes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_DeployChutes", _args));
}

inline ::krpc::Stream<bool> MechJeb::LandingGuidance::deploy_gears_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_DeployGears", _args));
}

inline ::krpc::Stream<bool> MechJeb::LandingGuidance::enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_Enabled", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::LandingGuidance::limit_chutes_stage_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_LimitChutesStage", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::LandingGuidance::limit_gears_stage_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_LimitGearsStage", _args));
}

inline ::krpc::Stream<bool> MechJeb::LandingGuidance::rcs_adjustment_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_RCSAdjustment", _args));
}

inline ::krpc::Stream<std::string> MechJeb::LandingGuidance::status_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_Status", _args));
}

inline ::krpc::Stream<double> MechJeb::LandingGuidance::touchdown_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "LandingGuidance_get_TouchdownSpeed", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::abort_autoland_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_AbortAutoland", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::get_target_position_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_GetTargetPosition", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::get_target_string_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_GetTargetString", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::land_at_target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_LandAtTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::land_somewhere_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_LandSomewhere", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::pick_target_on_map_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_PickTargetOnMap", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_target_call(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return this->_connection.build_call("MechJeb", "LandingGuidance_SetTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::autowarp_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_Autowarp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_autowarp_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "LandingGuidance_set_Autowarp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::deploy_chutes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_DeployChutes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_deploy_chutes_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "LandingGuidance_set_DeployChutes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::deploy_gears_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_DeployGears", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_deploy_gears_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "LandingGuidance_set_DeployGears", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "LandingGuidance_set_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::limit_chutes_stage_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_LimitChutesStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_limit_chutes_stage_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "LandingGuidance_set_LimitChutesStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::limit_gears_stage_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_LimitGearsStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_limit_gears_stage_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "LandingGuidance_set_LimitGearsStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::rcs_adjustment_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_RCSAdjustment", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_rcs_adjustment_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "LandingGuidance_set_RCSAdjustment", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::status_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_Status", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::touchdown_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "LandingGuidance_get_TouchdownSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_touchdown_speed_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "LandingGuidance_set_TouchdownSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::abort_autoland_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_AbortAutoland");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::get_target_position_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_GetTargetPosition");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::get_target_string_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_GetTargetString");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::land_at_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_LandAtTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::land_somewhere_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_LandSomewhere");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::pick_target_on_map_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_PickTargetOnMap");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_SetTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::autowarp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_Autowarp");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_autowarp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_set_Autowarp");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::deploy_chutes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_DeployChutes");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_deploy_chutes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_set_DeployChutes");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::deploy_gears_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_DeployGears");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_deploy_gears_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_set_DeployGears");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_set_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::limit_chutes_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_LimitChutesStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_limit_chutes_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_set_LimitChutesStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::limit_gears_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_LimitGearsStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_limit_gears_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_set_LimitGearsStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::rcs_adjustment_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_RCSAdjustment");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_rcs_adjustment_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_set_RCSAdjustment");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::status_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_Status");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::touchdown_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_get_TouchdownSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::LandingGuidance::set_touchdown_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "LandingGuidance_set_TouchdownSpeed");
}

inline MechJeb::ManeuverPlanner::ManeuverPlanner():
  RemoteObject("MechJeb::ManeuverPlanner") {}

inline MechJeb::ManeuverPlanner::ManeuverPlanner(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::ManeuverPlanner", id) {}

inline void MechJeb::ManeuverPlanner::abort_node_execution() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "ManeuverPlanner_AbortNodeExecution", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::ManeuverPlanner::execute_all_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "ManeuverPlanner_ExecuteAllNodes", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::ManeuverPlanner::execute_next_node() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "ManeuverPlanner_ExecuteNextNode", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ManeuverPlanner::autowarp() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_Autowarp", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ManeuverPlanner::set_autowarp(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ManeuverPlanner_set_Autowarp", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ManeuverPlanner::executing_node() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_ExecutingNode", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::ManeuverPlanner::kill_roll_rotation() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_KillRollRotation", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ManeuverPlanner::set_kill_roll_rotation(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ManeuverPlanner_set_KillRollRotation", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ManeuverPlanner::lead_time() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_LeadTime", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ManeuverPlanner::set_lead_time(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ManeuverPlanner_set_LeadTime", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::OperationAdvancedTransfer MechJeb::ManeuverPlanner::operation_advanced_transfer() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationAdvancedTransfer", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationAdvancedTransfer _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationApoapsis MechJeb::ManeuverPlanner::operation_apoapsis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationApoapsis", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationApoapsis _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationCircularize MechJeb::ManeuverPlanner::operation_circularize() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationCircularize", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationCircularize _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationCourseCorrection MechJeb::ManeuverPlanner::operation_course_correction() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationCourseCorrection", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationCourseCorrection _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationEccentricity MechJeb::ManeuverPlanner::operation_eccentricity() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationEccentricity", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationEccentricity _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationEllipticize MechJeb::ManeuverPlanner::operation_ellipticize() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationEllipticize", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationEllipticize _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationInclination MechJeb::ManeuverPlanner::operation_inclination() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationInclination", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationInclination _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationInterplanetaryTransfer MechJeb::ManeuverPlanner::operation_interplanetary_transfer() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationInterplanetaryTransfer", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationInterplanetaryTransfer _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationKillRelVel MechJeb::ManeuverPlanner::operation_kill_rel_vel() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationKillRelVel", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationKillRelVel _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationLambert MechJeb::ManeuverPlanner::operation_lambert() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationLambert", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationLambert _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationLan MechJeb::ManeuverPlanner::operation_lan() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationLan", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationLan _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationLongitude MechJeb::ManeuverPlanner::operation_longitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationLongitude", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationLongitude _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationMoonReturn MechJeb::ManeuverPlanner::operation_moon_return() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationMoonReturn", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationMoonReturn _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationPeriapsis MechJeb::ManeuverPlanner::operation_periapsis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationPeriapsis", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationPeriapsis _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationPlane MechJeb::ManeuverPlanner::operation_plane() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationPlane", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationPlane _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationResonantOrbit MechJeb::ManeuverPlanner::operation_resonant_orbit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationResonantOrbit", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationResonantOrbit _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationSemiMajor MechJeb::ManeuverPlanner::operation_semi_major() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationSemiMajor", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationSemiMajor _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::OperationTransfer MechJeb::ManeuverPlanner::operation_transfer() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_OperationTransfer", _args, ::krpc::Connection::Returns::value);
  MechJeb::OperationTransfer _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::ManeuverPlanner::rcs_only() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ManeuverPlanner_get_RCSOnly", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ManeuverPlanner::set_rcs_only(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ManeuverPlanner_set_RCSOnly", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> MechJeb::ManeuverPlanner::abort_node_execution_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_AbortNodeExecution", _args));
}

inline ::krpc::Stream<void> MechJeb::ManeuverPlanner::execute_all_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_ExecuteAllNodes", _args));
}

inline ::krpc::Stream<void> MechJeb::ManeuverPlanner::execute_next_node_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_ExecuteNextNode", _args));
}

inline ::krpc::Stream<bool> MechJeb::ManeuverPlanner::autowarp_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_Autowarp", _args));
}

inline ::krpc::Stream<bool> MechJeb::ManeuverPlanner::executing_node_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_ExecutingNode", _args));
}

inline ::krpc::Stream<bool> MechJeb::ManeuverPlanner::kill_roll_rotation_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_KillRollRotation", _args));
}

inline ::krpc::Stream<double> MechJeb::ManeuverPlanner::lead_time_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_LeadTime", _args));
}

inline ::krpc::Stream<MechJeb::OperationAdvancedTransfer> MechJeb::ManeuverPlanner::operation_advanced_transfer_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationAdvancedTransfer>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationAdvancedTransfer", _args));
}

inline ::krpc::Stream<MechJeb::OperationApoapsis> MechJeb::ManeuverPlanner::operation_apoapsis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationApoapsis>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationApoapsis", _args));
}

inline ::krpc::Stream<MechJeb::OperationCircularize> MechJeb::ManeuverPlanner::operation_circularize_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationCircularize>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationCircularize", _args));
}

inline ::krpc::Stream<MechJeb::OperationCourseCorrection> MechJeb::ManeuverPlanner::operation_course_correction_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationCourseCorrection>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationCourseCorrection", _args));
}

inline ::krpc::Stream<MechJeb::OperationEccentricity> MechJeb::ManeuverPlanner::operation_eccentricity_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationEccentricity>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationEccentricity", _args));
}

inline ::krpc::Stream<MechJeb::OperationEllipticize> MechJeb::ManeuverPlanner::operation_ellipticize_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationEllipticize>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationEllipticize", _args));
}

inline ::krpc::Stream<MechJeb::OperationInclination> MechJeb::ManeuverPlanner::operation_inclination_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationInclination>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationInclination", _args));
}

inline ::krpc::Stream<MechJeb::OperationInterplanetaryTransfer> MechJeb::ManeuverPlanner::operation_interplanetary_transfer_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationInterplanetaryTransfer>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationInterplanetaryTransfer", _args));
}

inline ::krpc::Stream<MechJeb::OperationKillRelVel> MechJeb::ManeuverPlanner::operation_kill_rel_vel_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationKillRelVel>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationKillRelVel", _args));
}

inline ::krpc::Stream<MechJeb::OperationLambert> MechJeb::ManeuverPlanner::operation_lambert_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationLambert>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationLambert", _args));
}

inline ::krpc::Stream<MechJeb::OperationLan> MechJeb::ManeuverPlanner::operation_lan_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationLan>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationLan", _args));
}

inline ::krpc::Stream<MechJeb::OperationLongitude> MechJeb::ManeuverPlanner::operation_longitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationLongitude>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationLongitude", _args));
}

inline ::krpc::Stream<MechJeb::OperationMoonReturn> MechJeb::ManeuverPlanner::operation_moon_return_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationMoonReturn>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationMoonReturn", _args));
}

inline ::krpc::Stream<MechJeb::OperationPeriapsis> MechJeb::ManeuverPlanner::operation_periapsis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationPeriapsis>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationPeriapsis", _args));
}

inline ::krpc::Stream<MechJeb::OperationPlane> MechJeb::ManeuverPlanner::operation_plane_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationPlane>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationPlane", _args));
}

inline ::krpc::Stream<MechJeb::OperationResonantOrbit> MechJeb::ManeuverPlanner::operation_resonant_orbit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationResonantOrbit>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationResonantOrbit", _args));
}

inline ::krpc::Stream<MechJeb::OperationSemiMajor> MechJeb::ManeuverPlanner::operation_semi_major_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationSemiMajor>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationSemiMajor", _args));
}

inline ::krpc::Stream<MechJeb::OperationTransfer> MechJeb::ManeuverPlanner::operation_transfer_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::OperationTransfer>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationTransfer", _args));
}

inline ::krpc::Stream<bool> MechJeb::ManeuverPlanner::rcs_only_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ManeuverPlanner_get_RCSOnly", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::abort_node_execution_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_AbortNodeExecution", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::execute_all_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_ExecuteAllNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::execute_next_node_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_ExecuteNextNode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::autowarp_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_Autowarp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::set_autowarp_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_set_Autowarp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::executing_node_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_ExecutingNode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::kill_roll_rotation_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_KillRollRotation", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::set_kill_roll_rotation_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_set_KillRollRotation", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::lead_time_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_LeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::set_lead_time_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_set_LeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_advanced_transfer_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationAdvancedTransfer", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_apoapsis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationApoapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_circularize_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationCircularize", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_course_correction_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationCourseCorrection", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_eccentricity_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationEccentricity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_ellipticize_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationEllipticize", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_inclination_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationInclination", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_interplanetary_transfer_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationInterplanetaryTransfer", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_kill_rel_vel_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationKillRelVel", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_lambert_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationLambert", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_lan_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationLan", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_longitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationLongitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_moon_return_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationMoonReturn", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_periapsis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationPeriapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_plane_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationPlane", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_resonant_orbit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationResonantOrbit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_semi_major_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationSemiMajor", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_transfer_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_OperationTransfer", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::rcs_only_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_get_RCSOnly", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::set_rcs_only_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ManeuverPlanner_set_RCSOnly", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::abort_node_execution_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_AbortNodeExecution");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::execute_all_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_ExecuteAllNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::execute_next_node_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_ExecuteNextNode");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::autowarp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_Autowarp");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::set_autowarp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_set_Autowarp");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::executing_node_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_ExecutingNode");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::kill_roll_rotation_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_KillRollRotation");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::set_kill_roll_rotation_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_set_KillRollRotation");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_LeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::set_lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_set_LeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_advanced_transfer_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationAdvancedTransfer");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_apoapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationApoapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_circularize_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationCircularize");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_course_correction_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationCourseCorrection");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_eccentricity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationEccentricity");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_ellipticize_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationEllipticize");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_inclination_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationInclination");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_interplanetary_transfer_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationInterplanetaryTransfer");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_kill_rel_vel_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationKillRelVel");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_lambert_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationLambert");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_lan_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationLan");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_longitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationLongitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_moon_return_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationMoonReturn");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_periapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationPeriapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_plane_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationPlane");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_resonant_orbit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationResonantOrbit");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_semi_major_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationSemiMajor");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::operation_transfer_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_OperationTransfer");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::rcs_only_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_get_RCSOnly");
}

inline ::krpc::schema::ProcedureCall MechJeb::ManeuverPlanner::set_rcs_only_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ManeuverPlanner_set_RCSOnly");
}

inline MechJeb::OperationAdvancedTransfer::OperationAdvancedTransfer():
  RemoteObject("MechJeb::OperationAdvancedTransfer") {}

inline MechJeb::OperationAdvancedTransfer::OperationAdvancedTransfer(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationAdvancedTransfer", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationAdvancedTransfer::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationAdvancedTransfer::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::OperationAdvancedTransfer::include_capture_burn() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_get_IncludeCaptureBurn", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationAdvancedTransfer::set_include_capture_burn(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_set_IncludeCaptureBurn", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::OperationAdvancedTransfer::max_arrival_time() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_get_MaxArrivalTime", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationAdvancedTransfer::set_max_arrival_time(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_set_MaxArrivalTime", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::OperationAdvancedTransfer::periapsis_height() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_get_PeriapsisHeight", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationAdvancedTransfer::set_periapsis_height(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_set_PeriapsisHeight", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::OperationAdvancedTransfer::search_progress() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_get_SearchProgress", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::OperationAdvancedTransfer::searching() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationAdvancedTransfer_get_Searching", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationAdvancedTransfer::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationAdvancedTransfer::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_ErrorMessage", _args));
}

inline ::krpc::Stream<bool> MechJeb::OperationAdvancedTransfer::include_capture_burn_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_IncludeCaptureBurn", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationAdvancedTransfer::max_arrival_time_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_MaxArrivalTime", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationAdvancedTransfer::periapsis_height_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_PeriapsisHeight", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::OperationAdvancedTransfer::search_progress_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_SearchProgress", _args));
}

inline ::krpc::Stream<bool> MechJeb::OperationAdvancedTransfer::searching_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_Searching", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::include_capture_burn_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_IncludeCaptureBurn", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::set_include_capture_burn_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_set_IncludeCaptureBurn", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::max_arrival_time_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_MaxArrivalTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::set_max_arrival_time_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_set_MaxArrivalTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::periapsis_height_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_PeriapsisHeight", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::set_periapsis_height_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_set_PeriapsisHeight", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::search_progress_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_SearchProgress", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::searching_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationAdvancedTransfer_get_Searching", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::include_capture_burn_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_get_IncludeCaptureBurn");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::set_include_capture_burn_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_set_IncludeCaptureBurn");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::max_arrival_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_get_MaxArrivalTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::set_max_arrival_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_set_MaxArrivalTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::periapsis_height_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_get_PeriapsisHeight");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::set_periapsis_height_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_set_PeriapsisHeight");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::search_progress_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_get_SearchProgress");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationAdvancedTransfer::searching_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationAdvancedTransfer_get_Searching");
}

inline MechJeb::OperationApoapsis::OperationApoapsis():
  RemoteObject("MechJeb::OperationApoapsis") {}

inline MechJeb::OperationApoapsis::OperationApoapsis(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationApoapsis", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationApoapsis::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationApoapsis_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationApoapsis::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationApoapsis_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationApoapsis::new_apoapsis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationApoapsis_get_NewApoapsis", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationApoapsis::set_new_apoapsis(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationApoapsis_set_NewApoapsis", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationApoapsis::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationApoapsis_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationApoapsis::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationApoapsis_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationApoapsis::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationApoapsis_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationApoapsis::new_apoapsis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationApoapsis_get_NewApoapsis", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationApoapsis::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationApoapsis_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationApoapsis_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationApoapsis_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::new_apoapsis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationApoapsis_get_NewApoapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::set_new_apoapsis_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationApoapsis_set_NewApoapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationApoapsis_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationApoapsis_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationApoapsis_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::new_apoapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationApoapsis_get_NewApoapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::set_new_apoapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationApoapsis_set_NewApoapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationApoapsis::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationApoapsis_get_TimeSelector");
}

inline MechJeb::OperationCircularize::OperationCircularize():
  RemoteObject("MechJeb::OperationCircularize") {}

inline MechJeb::OperationCircularize::OperationCircularize(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationCircularize", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationCircularize::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationCircularize_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationCircularize::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationCircularize_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::TimeSelector MechJeb::OperationCircularize::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationCircularize_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationCircularize::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationCircularize_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationCircularize::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationCircularize_get_ErrorMessage", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationCircularize::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationCircularize_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCircularize::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationCircularize_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCircularize::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationCircularize_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCircularize::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationCircularize_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCircularize::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCircularize_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCircularize::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCircularize_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCircularize::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCircularize_get_TimeSelector");
}

inline MechJeb::OperationCourseCorrection::OperationCourseCorrection():
  RemoteObject("MechJeb::OperationCourseCorrection") {}

inline MechJeb::OperationCourseCorrection::OperationCourseCorrection(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationCourseCorrection", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationCourseCorrection::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationCourseCorrection_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationCourseCorrection::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationCourseCorrection_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationCourseCorrection::final_periapsis_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationCourseCorrection_get_FinalPeriapsisAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationCourseCorrection::set_final_periapsis_altitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationCourseCorrection_set_FinalPeriapsisAltitude", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::OperationCourseCorrection::intercept_distance() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationCourseCorrection_get_InterceptDistance", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationCourseCorrection::set_intercept_distance(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationCourseCorrection_set_InterceptDistance", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationCourseCorrection::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationCourseCorrection_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationCourseCorrection::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationCourseCorrection_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationCourseCorrection::final_periapsis_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationCourseCorrection_get_FinalPeriapsisAltitude", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationCourseCorrection::intercept_distance_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationCourseCorrection_get_InterceptDistance", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationCourseCorrection_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationCourseCorrection_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::final_periapsis_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationCourseCorrection_get_FinalPeriapsisAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::set_final_periapsis_altitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationCourseCorrection_set_FinalPeriapsisAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::intercept_distance_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationCourseCorrection_get_InterceptDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::set_intercept_distance_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationCourseCorrection_set_InterceptDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCourseCorrection_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCourseCorrection_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::final_periapsis_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCourseCorrection_get_FinalPeriapsisAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::set_final_periapsis_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCourseCorrection_set_FinalPeriapsisAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::intercept_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCourseCorrection_get_InterceptDistance");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationCourseCorrection::set_intercept_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationCourseCorrection_set_InterceptDistance");
}

inline MechJeb::OperationEccentricity::OperationEccentricity():
  RemoteObject("MechJeb::OperationEccentricity") {}

inline MechJeb::OperationEccentricity::OperationEccentricity(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationEccentricity", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationEccentricity::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEccentricity_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationEccentricity::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEccentricity_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationEccentricity::new_eccentricity() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEccentricity_get_NewEccentricity", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationEccentricity::set_new_eccentricity(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationEccentricity_set_NewEccentricity", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationEccentricity::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEccentricity_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationEccentricity::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationEccentricity_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationEccentricity::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationEccentricity_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationEccentricity::new_eccentricity_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationEccentricity_get_NewEccentricity", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationEccentricity::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationEccentricity_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEccentricity_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEccentricity_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::new_eccentricity_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEccentricity_get_NewEccentricity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::set_new_eccentricity_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationEccentricity_set_NewEccentricity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEccentricity_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEccentricity_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEccentricity_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::new_eccentricity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEccentricity_get_NewEccentricity");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::set_new_eccentricity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEccentricity_set_NewEccentricity");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEccentricity::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEccentricity_get_TimeSelector");
}

inline MechJeb::OperationEllipticize::OperationEllipticize():
  RemoteObject("MechJeb::OperationEllipticize") {}

inline MechJeb::OperationEllipticize::OperationEllipticize(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationEllipticize", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationEllipticize::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEllipticize_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationEllipticize::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEllipticize_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationEllipticize::new_apoapsis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEllipticize_get_NewApoapsis", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationEllipticize::set_new_apoapsis(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationEllipticize_set_NewApoapsis", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::OperationEllipticize::new_periapsis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEllipticize_get_NewPeriapsis", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationEllipticize::set_new_periapsis(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationEllipticize_set_NewPeriapsis", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationEllipticize::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationEllipticize_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationEllipticize::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationEllipticize_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationEllipticize::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationEllipticize_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationEllipticize::new_apoapsis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationEllipticize_get_NewApoapsis", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationEllipticize::new_periapsis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationEllipticize_get_NewPeriapsis", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationEllipticize::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationEllipticize_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEllipticize_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEllipticize_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::new_apoapsis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEllipticize_get_NewApoapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::set_new_apoapsis_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationEllipticize_set_NewApoapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::new_periapsis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEllipticize_get_NewPeriapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::set_new_periapsis_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationEllipticize_set_NewPeriapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationEllipticize_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEllipticize_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEllipticize_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::new_apoapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEllipticize_get_NewApoapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::set_new_apoapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEllipticize_set_NewApoapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::new_periapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEllipticize_get_NewPeriapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::set_new_periapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEllipticize_set_NewPeriapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationEllipticize::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationEllipticize_get_TimeSelector");
}

inline MechJeb::OperationInclination::OperationInclination():
  RemoteObject("MechJeb::OperationInclination") {}

inline MechJeb::OperationInclination::OperationInclination(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationInclination", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationInclination::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationInclination_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationInclination::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationInclination_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationInclination::new_inclination() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationInclination_get_NewInclination", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationInclination::set_new_inclination(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationInclination_set_NewInclination", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationInclination::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationInclination_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationInclination::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationInclination_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationInclination::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationInclination_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationInclination::new_inclination_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationInclination_get_NewInclination", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationInclination::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationInclination_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationInclination_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationInclination_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::new_inclination_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationInclination_get_NewInclination", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::set_new_inclination_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationInclination_set_NewInclination", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationInclination_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInclination_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInclination_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::new_inclination_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInclination_get_NewInclination");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::set_new_inclination_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInclination_set_NewInclination");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInclination::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInclination_get_TimeSelector");
}

inline MechJeb::OperationInterplanetaryTransfer::OperationInterplanetaryTransfer():
  RemoteObject("MechJeb::OperationInterplanetaryTransfer") {}

inline MechJeb::OperationInterplanetaryTransfer::OperationInterplanetaryTransfer(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationInterplanetaryTransfer", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationInterplanetaryTransfer::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationInterplanetaryTransfer_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationInterplanetaryTransfer::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationInterplanetaryTransfer_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::OperationInterplanetaryTransfer::wait_for_phase_angle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationInterplanetaryTransfer_get_WaitForPhaseAngle", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationInterplanetaryTransfer::set_wait_for_phase_angle(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationInterplanetaryTransfer_set_WaitForPhaseAngle", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationInterplanetaryTransfer::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationInterplanetaryTransfer_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationInterplanetaryTransfer::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationInterplanetaryTransfer_get_ErrorMessage", _args));
}

inline ::krpc::Stream<bool> MechJeb::OperationInterplanetaryTransfer::wait_for_phase_angle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "OperationInterplanetaryTransfer_get_WaitForPhaseAngle", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInterplanetaryTransfer::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationInterplanetaryTransfer_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInterplanetaryTransfer::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationInterplanetaryTransfer_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInterplanetaryTransfer::wait_for_phase_angle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationInterplanetaryTransfer_get_WaitForPhaseAngle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInterplanetaryTransfer::set_wait_for_phase_angle_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationInterplanetaryTransfer_set_WaitForPhaseAngle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInterplanetaryTransfer::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInterplanetaryTransfer_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInterplanetaryTransfer::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInterplanetaryTransfer_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInterplanetaryTransfer::wait_for_phase_angle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInterplanetaryTransfer_get_WaitForPhaseAngle");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationInterplanetaryTransfer::set_wait_for_phase_angle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationInterplanetaryTransfer_set_WaitForPhaseAngle");
}

inline MechJeb::OperationKillRelVel::OperationKillRelVel():
  RemoteObject("MechJeb::OperationKillRelVel") {}

inline MechJeb::OperationKillRelVel::OperationKillRelVel(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationKillRelVel", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationKillRelVel::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationKillRelVel_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationKillRelVel::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationKillRelVel_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::TimeSelector MechJeb::OperationKillRelVel::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationKillRelVel_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationKillRelVel::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationKillRelVel_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationKillRelVel::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationKillRelVel_get_ErrorMessage", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationKillRelVel::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationKillRelVel_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationKillRelVel::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationKillRelVel_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationKillRelVel::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationKillRelVel_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationKillRelVel::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationKillRelVel_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationKillRelVel::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationKillRelVel_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationKillRelVel::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationKillRelVel_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationKillRelVel::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationKillRelVel_get_TimeSelector");
}

inline MechJeb::OperationLambert::OperationLambert():
  RemoteObject("MechJeb::OperationLambert") {}

inline MechJeb::OperationLambert::OperationLambert(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationLambert", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationLambert::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLambert_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationLambert::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLambert_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationLambert::intercept_interval() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLambert_get_InterceptInterval", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationLambert::set_intercept_interval(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationLambert_set_InterceptInterval", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationLambert::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLambert_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationLambert::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationLambert_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationLambert::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationLambert_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationLambert::intercept_interval_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationLambert_get_InterceptInterval", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationLambert::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationLambert_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLambert_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLambert_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::intercept_interval_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLambert_get_InterceptInterval", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::set_intercept_interval_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationLambert_set_InterceptInterval", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLambert_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLambert_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLambert_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::intercept_interval_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLambert_get_InterceptInterval");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::set_intercept_interval_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLambert_set_InterceptInterval");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLambert::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLambert_get_TimeSelector");
}

inline MechJeb::OperationLan::OperationLan():
  RemoteObject("MechJeb::OperationLan") {}

inline MechJeb::OperationLan::OperationLan(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationLan", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationLan::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLan_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationLan::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLan_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationLan::new_lan() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLan_get_NewLAN", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationLan::set_new_lan(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationLan_set_NewLAN", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationLan::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLan_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationLan::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationLan_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationLan::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationLan_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationLan::new_lan_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationLan_get_NewLAN", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationLan::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationLan_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLan_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLan_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::new_lan_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLan_get_NewLAN", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::set_new_lan_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationLan_set_NewLAN", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLan_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLan_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLan_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::new_lan_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLan_get_NewLAN");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::set_new_lan_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLan_set_NewLAN");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLan::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLan_get_TimeSelector");
}

inline MechJeb::OperationLongitude::OperationLongitude():
  RemoteObject("MechJeb::OperationLongitude") {}

inline MechJeb::OperationLongitude::OperationLongitude(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationLongitude", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationLongitude::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLongitude_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationLongitude::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLongitude_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationLongitude::new_surface_longitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLongitude_get_NewSurfaceLongitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationLongitude::set_new_surface_longitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationLongitude_set_NewSurfaceLongitude", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationLongitude::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationLongitude_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationLongitude::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationLongitude_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationLongitude::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationLongitude_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationLongitude::new_surface_longitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationLongitude_get_NewSurfaceLongitude", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationLongitude::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationLongitude_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLongitude_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLongitude_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::new_surface_longitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLongitude_get_NewSurfaceLongitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::set_new_surface_longitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationLongitude_set_NewSurfaceLongitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationLongitude_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLongitude_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLongitude_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::new_surface_longitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLongitude_get_NewSurfaceLongitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::set_new_surface_longitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLongitude_set_NewSurfaceLongitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationLongitude::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationLongitude_get_TimeSelector");
}

inline MechJeb::OperationMoonReturn::OperationMoonReturn():
  RemoteObject("MechJeb::OperationMoonReturn") {}

inline MechJeb::OperationMoonReturn::OperationMoonReturn(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationMoonReturn", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationMoonReturn::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationMoonReturn_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationMoonReturn::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationMoonReturn_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationMoonReturn::moon_return_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationMoonReturn_get_MoonReturnAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationMoonReturn::set_moon_return_altitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationMoonReturn_set_MoonReturnAltitude", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationMoonReturn::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationMoonReturn_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationMoonReturn::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationMoonReturn_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationMoonReturn::moon_return_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationMoonReturn_get_MoonReturnAltitude", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationMoonReturn::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationMoonReturn_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationMoonReturn::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationMoonReturn_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationMoonReturn::moon_return_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationMoonReturn_get_MoonReturnAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationMoonReturn::set_moon_return_altitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationMoonReturn_set_MoonReturnAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationMoonReturn::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationMoonReturn_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationMoonReturn::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationMoonReturn_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationMoonReturn::moon_return_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationMoonReturn_get_MoonReturnAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationMoonReturn::set_moon_return_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationMoonReturn_set_MoonReturnAltitude");
}

inline MechJeb::OperationPeriapsis::OperationPeriapsis():
  RemoteObject("MechJeb::OperationPeriapsis") {}

inline MechJeb::OperationPeriapsis::OperationPeriapsis(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationPeriapsis", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationPeriapsis::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationPeriapsis_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationPeriapsis::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationPeriapsis_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationPeriapsis::new_periapsis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationPeriapsis_get_NewPeriapsis", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationPeriapsis::set_new_periapsis(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationPeriapsis_set_NewPeriapsis", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationPeriapsis::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationPeriapsis_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationPeriapsis::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationPeriapsis_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationPeriapsis::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationPeriapsis_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationPeriapsis::new_periapsis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationPeriapsis_get_NewPeriapsis", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationPeriapsis::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationPeriapsis_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationPeriapsis_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationPeriapsis_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::new_periapsis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationPeriapsis_get_NewPeriapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::set_new_periapsis_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationPeriapsis_set_NewPeriapsis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationPeriapsis_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationPeriapsis_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationPeriapsis_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::new_periapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationPeriapsis_get_NewPeriapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::set_new_periapsis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationPeriapsis_set_NewPeriapsis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPeriapsis::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationPeriapsis_get_TimeSelector");
}

inline MechJeb::OperationPlane::OperationPlane():
  RemoteObject("MechJeb::OperationPlane") {}

inline MechJeb::OperationPlane::OperationPlane(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationPlane", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationPlane::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationPlane_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationPlane::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationPlane_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::TimeSelector MechJeb::OperationPlane::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationPlane_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationPlane::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationPlane_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationPlane::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationPlane_get_ErrorMessage", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationPlane::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationPlane_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPlane::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationPlane_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPlane::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationPlane_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPlane::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationPlane_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPlane::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationPlane_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPlane::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationPlane_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationPlane::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationPlane_get_TimeSelector");
}

inline MechJeb::OperationResonantOrbit::OperationResonantOrbit():
  RemoteObject("MechJeb::OperationResonantOrbit") {}

inline MechJeb::OperationResonantOrbit::OperationResonantOrbit(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationResonantOrbit", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationResonantOrbit::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationResonantOrbit_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationResonantOrbit::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationResonantOrbit_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline int32_t MechJeb::OperationResonantOrbit::resonance_denominator() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationResonantOrbit_get_ResonanceDenominator", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationResonantOrbit::set_resonance_denominator(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationResonantOrbit_set_ResonanceDenominator", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::OperationResonantOrbit::resonance_numerator() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationResonantOrbit_get_ResonanceNumerator", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationResonantOrbit::set_resonance_numerator(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationResonantOrbit_set_ResonanceNumerator", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationResonantOrbit::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationResonantOrbit_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationResonantOrbit::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationResonantOrbit_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationResonantOrbit::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationResonantOrbit_get_ErrorMessage", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::OperationResonantOrbit::resonance_denominator_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "OperationResonantOrbit_get_ResonanceDenominator", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::OperationResonantOrbit::resonance_numerator_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "OperationResonantOrbit_get_ResonanceNumerator", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationResonantOrbit::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationResonantOrbit_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationResonantOrbit_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationResonantOrbit_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::resonance_denominator_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationResonantOrbit_get_ResonanceDenominator", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::set_resonance_denominator_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationResonantOrbit_set_ResonanceDenominator", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::resonance_numerator_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationResonantOrbit_get_ResonanceNumerator", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::set_resonance_numerator_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationResonantOrbit_set_ResonanceNumerator", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationResonantOrbit_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationResonantOrbit_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationResonantOrbit_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::resonance_denominator_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationResonantOrbit_get_ResonanceDenominator");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::set_resonance_denominator_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationResonantOrbit_set_ResonanceDenominator");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::resonance_numerator_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationResonantOrbit_get_ResonanceNumerator");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::set_resonance_numerator_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationResonantOrbit_set_ResonanceNumerator");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationResonantOrbit::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationResonantOrbit_get_TimeSelector");
}

inline MechJeb::OperationSemiMajor::OperationSemiMajor():
  RemoteObject("MechJeb::OperationSemiMajor") {}

inline MechJeb::OperationSemiMajor::OperationSemiMajor(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationSemiMajor", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationSemiMajor::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationSemiMajor_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string MechJeb::OperationSemiMajor::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationSemiMajor_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationSemiMajor::new_semi_major_axis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationSemiMajor_get_NewSemiMajorAxis", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationSemiMajor::set_new_semi_major_axis(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationSemiMajor_set_NewSemiMajorAxis", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationSemiMajor::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationSemiMajor_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationSemiMajor::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationSemiMajor_MakeNodes", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationSemiMajor::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationSemiMajor_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationSemiMajor::new_semi_major_axis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationSemiMajor_get_NewSemiMajorAxis", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationSemiMajor::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationSemiMajor_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationSemiMajor_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationSemiMajor_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::new_semi_major_axis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationSemiMajor_get_NewSemiMajorAxis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::set_new_semi_major_axis_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationSemiMajor_set_NewSemiMajorAxis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationSemiMajor_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationSemiMajor_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationSemiMajor_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::new_semi_major_axis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationSemiMajor_get_NewSemiMajorAxis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::set_new_semi_major_axis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationSemiMajor_set_NewSemiMajorAxis");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationSemiMajor::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationSemiMajor_get_TimeSelector");
}

inline MechJeb::OperationTransfer::OperationTransfer():
  RemoteObject("MechJeb::OperationTransfer") {}

inline MechJeb::OperationTransfer::OperationTransfer(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::OperationTransfer", id) {}

inline std::vector<SpaceCenter::Node> MechJeb::OperationTransfer::make_nodes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationTransfer_MakeNodes", _args, ::krpc::Connection::Returns::value);
  std::vector<SpaceCenter::Node> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::OperationTransfer::capture() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationTransfer_get_Capture", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationTransfer::set_capture(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationTransfer_set_Capture", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::OperationTransfer::coplanar() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationTransfer_get_Coplanar", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationTransfer::set_coplanar(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationTransfer_set_Coplanar", _args, ::krpc::Connection::Returns::value);
}

inline std::string MechJeb::OperationTransfer::error_message() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationTransfer_get_ErrorMessage", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double MechJeb::OperationTransfer::lag_time() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationTransfer_get_LagTime", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationTransfer::set_lag_time(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationTransfer_set_LagTime", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::OperationTransfer::plan_capture() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationTransfer_get_PlanCapture", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationTransfer::set_plan_capture(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationTransfer_set_PlanCapture", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::OperationTransfer::rendezvous() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationTransfer_get_Rendezvous", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::OperationTransfer::set_rendezvous(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "OperationTransfer_set_Rendezvous", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeSelector MechJeb::OperationTransfer::time_selector() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "OperationTransfer_get_TimeSelector", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeSelector _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<SpaceCenter::Node>> MechJeb::OperationTransfer::make_nodes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<SpaceCenter::Node>>(this->_connection, this->_connection.build_call("MechJeb", "OperationTransfer_MakeNodes", _args));
}

inline ::krpc::Stream<bool> MechJeb::OperationTransfer::capture_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "OperationTransfer_get_Capture", _args));
}

inline ::krpc::Stream<bool> MechJeb::OperationTransfer::coplanar_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "OperationTransfer_get_Coplanar", _args));
}

inline ::krpc::Stream<std::string> MechJeb::OperationTransfer::error_message_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "OperationTransfer_get_ErrorMessage", _args));
}

inline ::krpc::Stream<double> MechJeb::OperationTransfer::lag_time_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "OperationTransfer_get_LagTime", _args));
}

inline ::krpc::Stream<bool> MechJeb::OperationTransfer::plan_capture_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "OperationTransfer_get_PlanCapture", _args));
}

inline ::krpc::Stream<bool> MechJeb::OperationTransfer::rendezvous_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "OperationTransfer_get_Rendezvous", _args));
}

inline ::krpc::Stream<MechJeb::TimeSelector> MechJeb::OperationTransfer::time_selector_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeSelector>(this->_connection, this->_connection.build_call("MechJeb", "OperationTransfer_get_TimeSelector", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::make_nodes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationTransfer_MakeNodes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::capture_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationTransfer_get_Capture", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_capture_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationTransfer_set_Capture", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::coplanar_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationTransfer_get_Coplanar", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_coplanar_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationTransfer_set_Coplanar", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::error_message_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationTransfer_get_ErrorMessage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::lag_time_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationTransfer_get_LagTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_lag_time_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationTransfer_set_LagTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::plan_capture_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationTransfer_get_PlanCapture", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_plan_capture_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationTransfer_set_PlanCapture", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::rendezvous_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationTransfer_get_Rendezvous", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_rendezvous_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "OperationTransfer_set_Rendezvous", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::time_selector_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "OperationTransfer_get_TimeSelector", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::make_nodes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_MakeNodes");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::capture_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_get_Capture");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_capture_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_set_Capture");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::coplanar_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_get_Coplanar");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_coplanar_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_set_Coplanar");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::error_message_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_get_ErrorMessage");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::lag_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_get_LagTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_lag_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_set_LagTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::plan_capture_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_get_PlanCapture");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_plan_capture_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_set_PlanCapture");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::rendezvous_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_get_Rendezvous");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::set_rendezvous_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_set_Rendezvous");
}

inline ::krpc::schema::ProcedureCall MechJeb::OperationTransfer::time_selector_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "OperationTransfer_get_TimeSelector");
}

inline MechJeb::PVGSettings::PVGSettings():
  RemoteObject("MechJeb::PVGSettings") {}

inline MechJeb::PVGSettings::PVGSettings(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::PVGSettings", id) {}

inline bool MechJeb::PVGSettings::coast_before_flag() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_CoastBeforeFlag", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_coast_before_flag(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_CoastBeforeFlag", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::PVGSettings::coast_stage() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_CoastStage", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_coast_stage(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_CoastStage", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::PVGSettings::coast_stage_flag() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_CoastStageFlag", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_coast_stage_flag(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_CoastStageFlag", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::dynamic_pressure_trigger() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_DynamicPressureTrigger", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_dynamic_pressure_trigger(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_DynamicPressureTrigger", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::PVGSettings::fixed_coast() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_FixedCoast", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_fixed_coast(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_FixedCoast", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::fixed_coast_length() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_FixedCoastLength", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_fixed_coast_length(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_FixedCoastLength", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::PVGSettings::last_stage() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_LastStage", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_last_stage(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_LastStage", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::limit_qa() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_LimitQa", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_limit_qa(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_LimitQa", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::min_delta_v() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_MinDeltaV", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_min_delta_v(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_MinDeltaV", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::PVGSettings::optimize_stage() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_OptimizeStage", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_optimize_stage(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_OptimizeStage", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::PVGSettings::optimize_stage_flag() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_OptimizeStageFlag", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_optimize_stage_flag(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_OptimizeStageFlag", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::pitch_rate() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_PitchRate", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_pitch_rate(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_PitchRate", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::pitch_start_velocity() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_PitchStartVelocity", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_pitch_start_velocity(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_PitchStartVelocity", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::spinup_angular_velocity() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_SpinupAngularVelocity", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_spinup_angular_velocity(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_SpinupAngularVelocity", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::spinup_lead_time() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_SpinupLeadTime", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_spinup_lead_time(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_SpinupLeadTime", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::PVGSettings::spinup_stage() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_SpinupStage", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_spinup_stage(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_SpinupStage", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::PVGSettings::spinup_stage_flag() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_SpinupStageFlag", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_spinup_stage_flag(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_SpinupStageFlag", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::PVGSettings::staging_trigger() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_StagingTrigger", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_staging_trigger(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_StagingTrigger", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::PVGSettings::staging_trigger_flag() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_StagingTriggerFlag", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_staging_trigger_flag(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_StagingTriggerFlag", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::PVGSettings::ullage_lead_time() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_UllageLeadTime", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_ullage_lead_time(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_UllageLeadTime", _args, ::krpc::Connection::Returns::value);
}

inline std::vector<int32_t> MechJeb::PVGSettings::unguided_stages() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_UnguidedStages", _args, ::krpc::Connection::Returns::value);
  std::vector<int32_t> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_unguided_stages(std::vector<int32_t> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_UnguidedStages", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::PVGSettings::unguided_stages_flag() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "PVGSettings_get_UnguidedStagesFlag", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::PVGSettings::set_unguided_stages_flag(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "PVGSettings_set_UnguidedStagesFlag", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<bool> MechJeb::PVGSettings::coast_before_flag_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_CoastBeforeFlag", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::PVGSettings::coast_stage_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_CoastStage", _args));
}

inline ::krpc::Stream<bool> MechJeb::PVGSettings::coast_stage_flag_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_CoastStageFlag", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::dynamic_pressure_trigger_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_DynamicPressureTrigger", _args));
}

inline ::krpc::Stream<bool> MechJeb::PVGSettings::fixed_coast_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_FixedCoast", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::fixed_coast_length_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_FixedCoastLength", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::PVGSettings::last_stage_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_LastStage", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::limit_qa_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_LimitQa", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::min_delta_v_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_MinDeltaV", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::PVGSettings::optimize_stage_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_OptimizeStage", _args));
}

inline ::krpc::Stream<bool> MechJeb::PVGSettings::optimize_stage_flag_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_OptimizeStageFlag", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::pitch_rate_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_PitchRate", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::pitch_start_velocity_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_PitchStartVelocity", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::spinup_angular_velocity_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_SpinupAngularVelocity", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::spinup_lead_time_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_SpinupLeadTime", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::PVGSettings::spinup_stage_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_SpinupStage", _args));
}

inline ::krpc::Stream<bool> MechJeb::PVGSettings::spinup_stage_flag_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_SpinupStageFlag", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::PVGSettings::staging_trigger_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_StagingTrigger", _args));
}

inline ::krpc::Stream<bool> MechJeb::PVGSettings::staging_trigger_flag_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_StagingTriggerFlag", _args));
}

inline ::krpc::Stream<double> MechJeb::PVGSettings::ullage_lead_time_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_UllageLeadTime", _args));
}

inline ::krpc::Stream<std::vector<int32_t>> MechJeb::PVGSettings::unguided_stages_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<int32_t>>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_UnguidedStages", _args));
}

inline ::krpc::Stream<bool> MechJeb::PVGSettings::unguided_stages_flag_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "PVGSettings_get_UnguidedStagesFlag", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::coast_before_flag_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_CoastBeforeFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_coast_before_flag_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_CoastBeforeFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::coast_stage_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_CoastStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_coast_stage_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_CoastStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::coast_stage_flag_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_CoastStageFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_coast_stage_flag_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_CoastStageFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::dynamic_pressure_trigger_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_DynamicPressureTrigger", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_dynamic_pressure_trigger_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_DynamicPressureTrigger", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::fixed_coast_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_FixedCoast", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_fixed_coast_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_FixedCoast", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::fixed_coast_length_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_FixedCoastLength", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_fixed_coast_length_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_FixedCoastLength", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::last_stage_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_LastStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_last_stage_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_LastStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::limit_qa_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_LimitQa", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_limit_qa_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_LimitQa", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::min_delta_v_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_MinDeltaV", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_min_delta_v_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_MinDeltaV", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::optimize_stage_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_OptimizeStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_optimize_stage_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_OptimizeStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::optimize_stage_flag_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_OptimizeStageFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_optimize_stage_flag_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_OptimizeStageFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::pitch_rate_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_PitchRate", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_pitch_rate_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_PitchRate", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::pitch_start_velocity_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_PitchStartVelocity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_pitch_start_velocity_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_PitchStartVelocity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::spinup_angular_velocity_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_SpinupAngularVelocity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_spinup_angular_velocity_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_SpinupAngularVelocity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::spinup_lead_time_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_SpinupLeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_spinup_lead_time_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_SpinupLeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::spinup_stage_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_SpinupStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_spinup_stage_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_SpinupStage", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::spinup_stage_flag_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_SpinupStageFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_spinup_stage_flag_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_SpinupStageFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::staging_trigger_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_StagingTrigger", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_staging_trigger_call(int32_t value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_StagingTrigger", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::staging_trigger_flag_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_StagingTriggerFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_staging_trigger_flag_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_StagingTriggerFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::ullage_lead_time_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_UllageLeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_ullage_lead_time_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_UllageLeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::unguided_stages_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_UnguidedStages", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_unguided_stages_call(std::vector<int32_t> value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_UnguidedStages", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::unguided_stages_flag_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "PVGSettings_get_UnguidedStagesFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_unguided_stages_flag_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "PVGSettings_set_UnguidedStagesFlag", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::coast_before_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_CoastBeforeFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_coast_before_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_CoastBeforeFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::coast_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_CoastStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_coast_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_CoastStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::coast_stage_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_CoastStageFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_coast_stage_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_CoastStageFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::dynamic_pressure_trigger_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_DynamicPressureTrigger");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_dynamic_pressure_trigger_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_DynamicPressureTrigger");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::fixed_coast_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_FixedCoast");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_fixed_coast_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_FixedCoast");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::fixed_coast_length_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_FixedCoastLength");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_fixed_coast_length_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_FixedCoastLength");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::last_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_LastStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_last_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_LastStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::limit_qa_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_LimitQa");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_limit_qa_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_LimitQa");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::min_delta_v_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_MinDeltaV");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_min_delta_v_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_MinDeltaV");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::optimize_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_OptimizeStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_optimize_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_OptimizeStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::optimize_stage_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_OptimizeStageFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_optimize_stage_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_OptimizeStageFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::pitch_rate_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_PitchRate");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_pitch_rate_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_PitchRate");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::pitch_start_velocity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_PitchStartVelocity");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_pitch_start_velocity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_PitchStartVelocity");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::spinup_angular_velocity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_SpinupAngularVelocity");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_spinup_angular_velocity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_SpinupAngularVelocity");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::spinup_lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_SpinupLeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_spinup_lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_SpinupLeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::spinup_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_SpinupStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_spinup_stage_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_SpinupStage");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::spinup_stage_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_SpinupStageFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_spinup_stage_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_SpinupStageFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::staging_trigger_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_StagingTrigger");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_staging_trigger_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_StagingTrigger");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::staging_trigger_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_StagingTriggerFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_staging_trigger_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_StagingTriggerFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::ullage_lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_UllageLeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_ullage_lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_UllageLeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::unguided_stages_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_UnguidedStages");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_unguided_stages_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_UnguidedStages");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::unguided_stages_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_get_UnguidedStagesFlag");
}

inline ::krpc::schema::ProcedureCall MechJeb::PVGSettings::set_unguided_stages_flag_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "PVGSettings_set_UnguidedStagesFlag");
}

inline MechJeb::RendezvousAutopilot::RendezvousAutopilot():
  RemoteObject("MechJeb::RendezvousAutopilot") {}

inline MechJeb::RendezvousAutopilot::RendezvousAutopilot(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::RendezvousAutopilot", id) {}

inline bool MechJeb::RendezvousAutopilot::autowarp() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RendezvousAutopilot_get_Autowarp", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RendezvousAutopilot::set_autowarp(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RendezvousAutopilot_set_Autowarp", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RendezvousAutopilot::desired_distance() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RendezvousAutopilot_get_DesiredDistance", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RendezvousAutopilot::set_desired_distance(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RendezvousAutopilot_set_DesiredDistance", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::RendezvousAutopilot::enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RendezvousAutopilot_get_Enabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RendezvousAutopilot::set_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RendezvousAutopilot_set_Enabled", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RendezvousAutopilot::max_closing_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RendezvousAutopilot_get_MaxClosingSpeed", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RendezvousAutopilot::set_max_closing_speed(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RendezvousAutopilot_set_MaxClosingSpeed", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RendezvousAutopilot::max_phasing_orbits() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RendezvousAutopilot_get_MaxPhasingOrbits", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RendezvousAutopilot::set_max_phasing_orbits(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RendezvousAutopilot_set_MaxPhasingOrbits", _args, ::krpc::Connection::Returns::value);
}

inline std::string MechJeb::RendezvousAutopilot::status() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RendezvousAutopilot_get_Status", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<bool> MechJeb::RendezvousAutopilot::autowarp_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_Autowarp", _args));
}

inline ::krpc::Stream<double> MechJeb::RendezvousAutopilot::desired_distance_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_DesiredDistance", _args));
}

inline ::krpc::Stream<bool> MechJeb::RendezvousAutopilot::enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_Enabled", _args));
}

inline ::krpc::Stream<double> MechJeb::RendezvousAutopilot::max_closing_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_MaxClosingSpeed", _args));
}

inline ::krpc::Stream<double> MechJeb::RendezvousAutopilot::max_phasing_orbits_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_MaxPhasingOrbits", _args));
}

inline ::krpc::Stream<std::string> MechJeb::RendezvousAutopilot::status_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_Status", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::autowarp_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_Autowarp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_autowarp_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_set_Autowarp", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::desired_distance_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_DesiredDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_desired_distance_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_set_DesiredDistance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_set_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::max_closing_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_MaxClosingSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_max_closing_speed_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_set_MaxClosingSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::max_phasing_orbits_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_MaxPhasingOrbits", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_max_phasing_orbits_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_set_MaxPhasingOrbits", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::status_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RendezvousAutopilot_get_Status", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::autowarp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_get_Autowarp");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_autowarp_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_set_Autowarp");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::desired_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_get_DesiredDistance");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_desired_distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_set_DesiredDistance");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_get_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_enabled_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_set_Enabled");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::max_closing_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_get_MaxClosingSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_max_closing_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_set_MaxClosingSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::max_phasing_orbits_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_get_MaxPhasingOrbits");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::set_max_phasing_orbits_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_set_MaxPhasingOrbits");
}

inline ::krpc::schema::ProcedureCall MechJeb::RendezvousAutopilot::status_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RendezvousAutopilot_get_Status");
}

inline MechJeb::RoverAutopilot::RoverAutopilot():
  RemoteObject("MechJeb::RoverAutopilot") {}

inline MechJeb::RoverAutopilot::RoverAutopilot(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::RoverAutopilot", id) {}

inline MechJeb::RoverWaypoint MechJeb::RoverAutopilot::add_target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_AddTarget", _args, ::krpc::Connection::Returns::value);
  MechJeb::RoverWaypoint _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::RoverWaypoint MechJeb::RoverAutopilot::add_waypoint(double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_AddWaypoint", _args, ::krpc::Connection::Returns::value);
  MechJeb::RoverWaypoint _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::clear_waypoints() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "RoverAutopilot_ClearWaypoints", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::RoverAutopilot::drive() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "RoverAutopilot_Drive", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::RoverAutopilot::drive_to_target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "RoverAutopilot_DriveToTarget", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::RoverAutopilot::stop() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "RoverAutopilot_Stop", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::RoverAutopilot::brake_on_eject() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_BrakeOnEject", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_brake_on_eject(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_BrakeOnEject", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::RoverAutopilot::brake_on_energy_depletion() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_BrakeOnEnergyDepletion", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_brake_on_energy_depletion(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_BrakeOnEnergyDepletion", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::RoverAutopilot::control_heading() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_ControlHeading", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_control_heading(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_ControlHeading", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::RoverAutopilot::control_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_ControlSpeed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_control_speed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_ControlSpeed", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RoverAutopilot::heading() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_Heading", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_heading(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_Heading", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RoverAutopilot::heading_error() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_HeadingError", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::RoverAutopilot::loop_waypoints() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_LoopWaypoints", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_loop_waypoints(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_LoopWaypoints", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RoverAutopilot::speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_Speed", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_speed(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_Speed", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RoverAutopilot::speed_error() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_SpeedError", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::RoverAutopilot::stability_control() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_StabilityControl", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_stability_control(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_StabilityControl", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RoverAutopilot::target_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_TargetSpeed", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::RoverAutopilot::warp_to_daylight() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_WarpToDaylight", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverAutopilot::set_warp_to_daylight(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverAutopilot_set_WarpToDaylight", _args, ::krpc::Connection::Returns::value);
}

inline int32_t MechJeb::RoverAutopilot::waypoint_index() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_WaypointIndex", _args, ::krpc::Connection::Returns::value);
  int32_t _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<MechJeb::RoverWaypoint> MechJeb::RoverAutopilot::waypoints() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverAutopilot_get_Waypoints", _args, ::krpc::Connection::Returns::value);
  std::vector<MechJeb::RoverWaypoint> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<MechJeb::RoverWaypoint> MechJeb::RoverAutopilot::add_target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::RoverWaypoint>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_AddTarget", _args));
}

inline ::krpc::Stream<MechJeb::RoverWaypoint> MechJeb::RoverAutopilot::add_waypoint_stream(double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return ::krpc::Stream<MechJeb::RoverWaypoint>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_AddWaypoint", _args));
}

inline ::krpc::Stream<void> MechJeb::RoverAutopilot::clear_waypoints_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_ClearWaypoints", _args));
}

inline ::krpc::Stream<void> MechJeb::RoverAutopilot::drive_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_Drive", _args));
}

inline ::krpc::Stream<void> MechJeb::RoverAutopilot::drive_to_target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_DriveToTarget", _args));
}

inline ::krpc::Stream<void> MechJeb::RoverAutopilot::stop_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_Stop", _args));
}

inline ::krpc::Stream<bool> MechJeb::RoverAutopilot::brake_on_eject_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_BrakeOnEject", _args));
}

inline ::krpc::Stream<bool> MechJeb::RoverAutopilot::brake_on_energy_depletion_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_BrakeOnEnergyDepletion", _args));
}

inline ::krpc::Stream<bool> MechJeb::RoverAutopilot::control_heading_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_ControlHeading", _args));
}

inline ::krpc::Stream<bool> MechJeb::RoverAutopilot::control_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_ControlSpeed", _args));
}

inline ::krpc::Stream<double> MechJeb::RoverAutopilot::heading_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_Heading", _args));
}

inline ::krpc::Stream<double> MechJeb::RoverAutopilot::heading_error_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_HeadingError", _args));
}

inline ::krpc::Stream<bool> MechJeb::RoverAutopilot::loop_waypoints_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_LoopWaypoints", _args));
}

inline ::krpc::Stream<double> MechJeb::RoverAutopilot::speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_Speed", _args));
}

inline ::krpc::Stream<double> MechJeb::RoverAutopilot::speed_error_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_SpeedError", _args));
}

inline ::krpc::Stream<bool> MechJeb::RoverAutopilot::stability_control_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_StabilityControl", _args));
}

inline ::krpc::Stream<double> MechJeb::RoverAutopilot::target_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_TargetSpeed", _args));
}

inline ::krpc::Stream<bool> MechJeb::RoverAutopilot::warp_to_daylight_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_WarpToDaylight", _args));
}

inline ::krpc::Stream<int32_t> MechJeb::RoverAutopilot::waypoint_index_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<int32_t>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_WaypointIndex", _args));
}

inline ::krpc::Stream<std::vector<MechJeb::RoverWaypoint>> MechJeb::RoverAutopilot::waypoints_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<MechJeb::RoverWaypoint>>(this->_connection, this->_connection.build_call("MechJeb", "RoverAutopilot_get_Waypoints", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::add_target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_AddTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::add_waypoint_call(double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_AddWaypoint", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::clear_waypoints_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_ClearWaypoints", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::drive_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_Drive", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::drive_to_target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_DriveToTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::stop_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_Stop", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::brake_on_eject_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_BrakeOnEject", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_brake_on_eject_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_BrakeOnEject", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::brake_on_energy_depletion_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_BrakeOnEnergyDepletion", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_brake_on_energy_depletion_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_BrakeOnEnergyDepletion", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::control_heading_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_ControlHeading", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_control_heading_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_ControlHeading", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::control_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_ControlSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_control_speed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_ControlSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::heading_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_Heading", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_heading_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_Heading", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::heading_error_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_HeadingError", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::loop_waypoints_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_LoopWaypoints", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_loop_waypoints_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_LoopWaypoints", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_Speed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_speed_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_Speed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::speed_error_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_SpeedError", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::stability_control_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_StabilityControl", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_stability_control_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_StabilityControl", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::target_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_TargetSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::warp_to_daylight_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_WarpToDaylight", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_warp_to_daylight_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_set_WarpToDaylight", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::waypoint_index_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_WaypointIndex", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::waypoints_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverAutopilot_get_Waypoints", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::add_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_AddTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::add_waypoint_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_AddWaypoint");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::clear_waypoints_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_ClearWaypoints");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::drive_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_Drive");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::drive_to_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_DriveToTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::stop_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_Stop");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::brake_on_eject_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_BrakeOnEject");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_brake_on_eject_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_BrakeOnEject");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::brake_on_energy_depletion_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_BrakeOnEnergyDepletion");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_brake_on_energy_depletion_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_BrakeOnEnergyDepletion");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::control_heading_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_ControlHeading");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_control_heading_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_ControlHeading");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::control_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_ControlSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_control_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_ControlSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::heading_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_Heading");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_heading_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_Heading");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::heading_error_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_HeadingError");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::loop_waypoints_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_LoopWaypoints");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_loop_waypoints_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_LoopWaypoints");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_Speed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_Speed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::speed_error_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_SpeedError");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::stability_control_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_StabilityControl");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_stability_control_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_StabilityControl");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::target_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_TargetSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::warp_to_daylight_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_WarpToDaylight");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::set_warp_to_daylight_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_set_WarpToDaylight");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::waypoint_index_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_WaypointIndex");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverAutopilot::waypoints_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverAutopilot_get_Waypoints");
}

inline MechJeb::RoverWaypoint::RoverWaypoint():
  RemoteObject("MechJeb::RoverWaypoint") {}

inline MechJeb::RoverWaypoint::RoverWaypoint(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::RoverWaypoint", id) {}

inline double MechJeb::RoverWaypoint::latitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverWaypoint_get_Latitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverWaypoint::set_latitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverWaypoint_set_Latitude", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::RoverWaypoint::longitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverWaypoint_get_Longitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverWaypoint::set_longitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverWaypoint_set_Longitude", _args, ::krpc::Connection::Returns::value);
}

inline float MechJeb::RoverWaypoint::max_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverWaypoint_get_MaxSpeed", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverWaypoint::set_max_speed(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverWaypoint_set_MaxSpeed", _args, ::krpc::Connection::Returns::value);
}

inline float MechJeb::RoverWaypoint::min_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverWaypoint_get_MinSpeed", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverWaypoint::set_min_speed(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverWaypoint_set_MinSpeed", _args, ::krpc::Connection::Returns::value);
}

inline std::string MechJeb::RoverWaypoint::name() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverWaypoint_get_Name", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverWaypoint::set_name(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverWaypoint_set_Name", _args, ::krpc::Connection::Returns::value);
}

inline float MechJeb::RoverWaypoint::radius() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "RoverWaypoint_get_Radius", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::RoverWaypoint::set_radius(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "RoverWaypoint_set_Radius", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<double> MechJeb::RoverWaypoint::latitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RoverWaypoint_get_Latitude", _args));
}

inline ::krpc::Stream<double> MechJeb::RoverWaypoint::longitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "RoverWaypoint_get_Longitude", _args));
}

inline ::krpc::Stream<float> MechJeb::RoverWaypoint::max_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("MechJeb", "RoverWaypoint_get_MaxSpeed", _args));
}

inline ::krpc::Stream<float> MechJeb::RoverWaypoint::min_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("MechJeb", "RoverWaypoint_get_MinSpeed", _args));
}

inline ::krpc::Stream<std::string> MechJeb::RoverWaypoint::name_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("MechJeb", "RoverWaypoint_get_Name", _args));
}

inline ::krpc::Stream<float> MechJeb::RoverWaypoint::radius_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("MechJeb", "RoverWaypoint_get_Radius", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::latitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_get_Latitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_latitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_set_Latitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::longitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_get_Longitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_longitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_set_Longitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::max_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_get_MaxSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_max_speed_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_set_MaxSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::min_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_get_MinSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_min_speed_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_set_MinSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::name_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_get_Name", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_name_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_set_Name", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::radius_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_get_Radius", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_radius_call(float value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "RoverWaypoint_set_Radius", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::latitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_get_Latitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_latitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_set_Latitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::longitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_get_Longitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_longitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_set_Longitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::max_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_get_MaxSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_max_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_set_MaxSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::min_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_get_MinSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_min_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_set_MinSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::name_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_get_Name");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_name_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_set_Name");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::radius_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_get_Radius");
}

inline ::krpc::schema::ProcedureCall MechJeb::RoverWaypoint::set_radius_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "RoverWaypoint_set_Radius");
}

inline MechJeb::SmartASS::SmartASS():
  RemoteObject("MechJeb::SmartASS") {}

inline MechJeb::SmartASS::SmartASS(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::SmartASS", id) {}

inline void MechJeb::SmartASS::update(bool reset_pid) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reset_pid));
  this->_connection.invoke("MechJeb", "SmartASS_Update", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::Direction MechJeb::SmartASS::advanced_direction() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_AdvancedDirection", _args, ::krpc::Connection::Returns::value);
  MechJeb::Direction _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_advanced_direction(MechJeb::Direction value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_AdvancedDirection", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::AttitudeReference MechJeb::SmartASS::advanced_reference() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_AdvancedReference", _args, ::krpc::Connection::Returns::value);
  MechJeb::AttitudeReference _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_advanced_reference(MechJeb::AttitudeReference value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_AdvancedReference", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::SmartASSAutopilotMode MechJeb::SmartASS::autopilot_mode() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_AutopilotMode", _args, ::krpc::Connection::Returns::value);
  MechJeb::SmartASSAutopilotMode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_autopilot_mode(MechJeb::SmartASSAutopilotMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_AutopilotMode", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::SmartASS::force_pitch() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_ForcePitch", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_force_pitch(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_ForcePitch", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::SmartASS::force_roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_ForceRoll", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_force_roll(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_ForceRoll", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::SmartASS::force_yaw() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_ForceYaw", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_force_yaw(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_ForceYaw", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::SmartASSInterfaceMode MechJeb::SmartASS::interface_mode() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_InterfaceMode", _args, ::krpc::Connection::Returns::value);
  MechJeb::SmartASSInterfaceMode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_interface_mode(MechJeb::SmartASSInterfaceMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_InterfaceMode", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::SmartASS::roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_Roll", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_roll(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_Roll", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::SmartASS::surface_heading() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_SurfaceHeading", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_surface_heading(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_SurfaceHeading", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::SmartASS::surface_pitch() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_SurfacePitch", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_surface_pitch(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_SurfacePitch", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::SmartASS::surface_roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_SurfaceRoll", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_surface_roll(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_SurfaceRoll", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::SmartASS::surface_vel_pitch() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_SurfaceVelPitch", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_surface_vel_pitch(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_SurfaceVelPitch", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::SmartASS::surface_vel_roll() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_SurfaceVelRoll", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_surface_vel_roll(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_SurfaceVelRoll", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::SmartASS::surface_vel_yaw() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartASS_get_SurfaceVelYaw", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartASS::set_surface_vel_yaw(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartASS_set_SurfaceVelYaw", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> MechJeb::SmartASS::update_stream(bool reset_pid) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reset_pid));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_Update", _args));
}

inline ::krpc::Stream<MechJeb::Direction> MechJeb::SmartASS::advanced_direction_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::Direction>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_AdvancedDirection", _args));
}

inline ::krpc::Stream<MechJeb::AttitudeReference> MechJeb::SmartASS::advanced_reference_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::AttitudeReference>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_AdvancedReference", _args));
}

inline ::krpc::Stream<MechJeb::SmartASSAutopilotMode> MechJeb::SmartASS::autopilot_mode_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::SmartASSAutopilotMode>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_AutopilotMode", _args));
}

inline ::krpc::Stream<bool> MechJeb::SmartASS::force_pitch_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_ForcePitch", _args));
}

inline ::krpc::Stream<bool> MechJeb::SmartASS::force_roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_ForceRoll", _args));
}

inline ::krpc::Stream<bool> MechJeb::SmartASS::force_yaw_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_ForceYaw", _args));
}

inline ::krpc::Stream<MechJeb::SmartASSInterfaceMode> MechJeb::SmartASS::interface_mode_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::SmartASSInterfaceMode>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_InterfaceMode", _args));
}

inline ::krpc::Stream<double> MechJeb::SmartASS::roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_Roll", _args));
}

inline ::krpc::Stream<double> MechJeb::SmartASS::surface_heading_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceHeading", _args));
}

inline ::krpc::Stream<double> MechJeb::SmartASS::surface_pitch_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_SurfacePitch", _args));
}

inline ::krpc::Stream<double> MechJeb::SmartASS::surface_roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceRoll", _args));
}

inline ::krpc::Stream<double> MechJeb::SmartASS::surface_vel_pitch_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceVelPitch", _args));
}

inline ::krpc::Stream<double> MechJeb::SmartASS::surface_vel_roll_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceVelRoll", _args));
}

inline ::krpc::Stream<double> MechJeb::SmartASS::surface_vel_yaw_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceVelYaw", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::update_call(bool reset_pid) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(reset_pid));
  return this->_connection.build_call("MechJeb", "SmartASS_Update", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::advanced_direction_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_AdvancedDirection", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_advanced_direction_call(MechJeb::Direction value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_AdvancedDirection", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::advanced_reference_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_AdvancedReference", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_advanced_reference_call(MechJeb::AttitudeReference value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_AdvancedReference", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::autopilot_mode_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_AutopilotMode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_autopilot_mode_call(MechJeb::SmartASSAutopilotMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_AutopilotMode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::force_pitch_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_ForcePitch", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_force_pitch_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_ForcePitch", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::force_roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_ForceRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_force_roll_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_ForceRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::force_yaw_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_ForceYaw", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_force_yaw_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_ForceYaw", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::interface_mode_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_InterfaceMode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_interface_mode_call(MechJeb::SmartASSInterfaceMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_InterfaceMode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_Roll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_roll_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_Roll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_heading_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceHeading", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_heading_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_SurfaceHeading", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_pitch_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_SurfacePitch", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_pitch_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_SurfacePitch", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_roll_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_SurfaceRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_vel_pitch_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceVelPitch", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_vel_pitch_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_SurfaceVelPitch", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_vel_roll_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceVelRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_vel_roll_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_SurfaceVelRoll", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_vel_yaw_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartASS_get_SurfaceVelYaw", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_vel_yaw_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartASS_set_SurfaceVelYaw", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::update_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_Update");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::advanced_direction_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_AdvancedDirection");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_advanced_direction_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_AdvancedDirection");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::advanced_reference_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_AdvancedReference");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_advanced_reference_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_AdvancedReference");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::autopilot_mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_AutopilotMode");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_autopilot_mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_AutopilotMode");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::force_pitch_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_ForcePitch");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_force_pitch_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_ForcePitch");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::force_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_ForceRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_force_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_ForceRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::force_yaw_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_ForceYaw");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_force_yaw_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_ForceYaw");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::interface_mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_InterfaceMode");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_interface_mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_InterfaceMode");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_Roll");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_Roll");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_heading_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_SurfaceHeading");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_heading_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_SurfaceHeading");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_pitch_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_SurfacePitch");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_pitch_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_SurfacePitch");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_SurfaceRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_SurfaceRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_vel_pitch_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_SurfaceVelPitch");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_vel_pitch_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_SurfaceVelPitch");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_vel_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_SurfaceVelRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_vel_roll_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_SurfaceVelRoll");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::surface_vel_yaw_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_get_SurfaceVelYaw");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartASS::set_surface_vel_yaw_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartASS_set_SurfaceVelYaw");
}

inline MechJeb::SmartRCS::SmartRCS():
  RemoteObject("MechJeb::SmartRCS") {}

inline MechJeb::SmartRCS::SmartRCS(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::SmartRCS", id) {}

inline bool MechJeb::SmartRCS::auto_disable_smart_rcs() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartRCS_get_AutoDisableSmartRCS", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartRCS::set_auto_disable_smart_rcs(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartRCS_set_AutoDisableSmartRCS", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::SmartRCSMode MechJeb::SmartRCS::mode() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartRCS_get_Mode", _args, ::krpc::Connection::Returns::value);
  MechJeb::SmartRCSMode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartRCS::set_mode(MechJeb::SmartRCSMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartRCS_set_Mode", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::SmartRCS::rcs_for_rotation() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartRCS_get_RCSForRotation", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartRCS::set_rcs_for_rotation(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartRCS_set_RCSForRotation", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::SmartRCS::rcs_throttle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "SmartRCS_get_RCSThrottle", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::SmartRCS::set_rcs_throttle(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "SmartRCS_set_RCSThrottle", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<bool> MechJeb::SmartRCS::auto_disable_smart_rcs_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "SmartRCS_get_AutoDisableSmartRCS", _args));
}

inline ::krpc::Stream<MechJeb::SmartRCSMode> MechJeb::SmartRCS::mode_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::SmartRCSMode>(this->_connection, this->_connection.build_call("MechJeb", "SmartRCS_get_Mode", _args));
}

inline ::krpc::Stream<bool> MechJeb::SmartRCS::rcs_for_rotation_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "SmartRCS_get_RCSForRotation", _args));
}

inline ::krpc::Stream<bool> MechJeb::SmartRCS::rcs_throttle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "SmartRCS_get_RCSThrottle", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::auto_disable_smart_rcs_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartRCS_get_AutoDisableSmartRCS", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::set_auto_disable_smart_rcs_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartRCS_set_AutoDisableSmartRCS", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::mode_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartRCS_get_Mode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::set_mode_call(MechJeb::SmartRCSMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartRCS_set_Mode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::rcs_for_rotation_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartRCS_get_RCSForRotation", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::set_rcs_for_rotation_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartRCS_set_RCSForRotation", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::rcs_throttle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "SmartRCS_get_RCSThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::set_rcs_throttle_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "SmartRCS_set_RCSThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::auto_disable_smart_rcs_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartRCS_get_AutoDisableSmartRCS");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::set_auto_disable_smart_rcs_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartRCS_set_AutoDisableSmartRCS");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartRCS_get_Mode");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::set_mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartRCS_set_Mode");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::rcs_for_rotation_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartRCS_get_RCSForRotation");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::set_rcs_for_rotation_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartRCS_set_RCSForRotation");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::rcs_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartRCS_get_RCSThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::SmartRCS::set_rcs_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "SmartRCS_set_RCSThrottle");
}

inline MechJeb::TargetController::TargetController():
  RemoteObject("MechJeb::TargetController") {}

inline MechJeb::TargetController::TargetController(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::TargetController", id) {}

inline void MechJeb::TargetController::set_direction_target(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  this->_connection.invoke("MechJeb", "TargetController_SetDirectionTarget", _args, ::krpc::Connection::Returns::value);
}

inline void MechJeb::TargetController::update_direction_target(std::tuple<double, double, double> direction) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(direction));
  this->_connection.invoke("MechJeb", "TargetController_UpdateDirectionTarget", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::TargetController::can_align() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_CanAlign", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float MechJeb::TargetController::distance() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_Distance", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> MechJeb::TargetController::docking_axis() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_DockingAxis", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::TargetController::normal_target_exists() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_NormalTargetExists", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> MechJeb::TargetController::position() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_Position", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::TargetController::position_target_exists() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_PositionTargetExists", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> MechJeb::TargetController::relative_position() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_RelativePosition", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::tuple<double, double, double> MechJeb::TargetController::relative_velocity() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_RelativeVelocity", _args, ::krpc::Connection::Returns::value);
  std::tuple<double, double, double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Orbit MechJeb::TargetController::target_orbit() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TargetController_get_TargetOrbit", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Orbit _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<void> MechJeb::TargetController::set_direction_target_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_SetDirectionTarget", _args));
}

inline ::krpc::Stream<void> MechJeb::TargetController::update_direction_target_stream(std::tuple<double, double, double> direction) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(direction));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_UpdateDirectionTarget", _args));
}

inline ::krpc::Stream<bool> MechJeb::TargetController::can_align_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_CanAlign", _args));
}

inline ::krpc::Stream<float> MechJeb::TargetController::distance_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_Distance", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> MechJeb::TargetController::docking_axis_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_DockingAxis", _args));
}

inline ::krpc::Stream<bool> MechJeb::TargetController::normal_target_exists_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_NormalTargetExists", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> MechJeb::TargetController::position_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_Position", _args));
}

inline ::krpc::Stream<bool> MechJeb::TargetController::position_target_exists_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_PositionTargetExists", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> MechJeb::TargetController::relative_position_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_RelativePosition", _args));
}

inline ::krpc::Stream<std::tuple<double, double, double>> MechJeb::TargetController::relative_velocity_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::tuple<double, double, double>>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_RelativeVelocity", _args));
}

inline ::krpc::Stream<SpaceCenter::Orbit> MechJeb::TargetController::target_orbit_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Orbit>(this->_connection, this->_connection.build_call("MechJeb", "TargetController_get_TargetOrbit", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::set_direction_target_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("MechJeb", "TargetController_SetDirectionTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::update_direction_target_call(std::tuple<double, double, double> direction) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(direction));
  return this->_connection.build_call("MechJeb", "TargetController_UpdateDirectionTarget", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::can_align_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_CanAlign", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::distance_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_Distance", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::docking_axis_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_DockingAxis", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::normal_target_exists_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_NormalTargetExists", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::position_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_Position", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::position_target_exists_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_PositionTargetExists", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::relative_position_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_RelativePosition", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::relative_velocity_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_RelativeVelocity", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::target_orbit_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TargetController_get_TargetOrbit", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::set_direction_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_SetDirectionTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::update_direction_target_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_UpdateDirectionTarget");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::can_align_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_CanAlign");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::distance_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_Distance");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::docking_axis_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_DockingAxis");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::normal_target_exists_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_NormalTargetExists");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::position_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_Position");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::position_target_exists_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_PositionTargetExists");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::relative_position_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_RelativePosition");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::relative_velocity_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_RelativeVelocity");
}

inline ::krpc::schema::ProcedureCall MechJeb::TargetController::target_orbit_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TargetController_get_TargetOrbit");
}

inline MechJeb::ThrustLimiter::ThrustLimiter():
  RemoteObject("MechJeb::ThrustLimiter") {}

inline MechJeb::ThrustLimiter::ThrustLimiter(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::ThrustLimiter", id) {}

inline bool MechJeb::ThrustLimiter::auto_rcs_ullaging() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_AutoRCSUllaging", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_auto_rcs_ullaging(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_AutoRCSUllaging", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ThrustLimiter::differential_throttle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_DifferentialThrottle", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_differential_throttle(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_DifferentialThrottle", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::DifferentialThrottleStatus MechJeb::ThrustLimiter::differential_throttle_status() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_DifferentialThrottleStatus", _args, ::krpc::Connection::Returns::value);
  MechJeb::DifferentialThrottleStatus _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::ThrustLimiter::electric_throttle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_ElectricThrottle", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_electric_throttle(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_ElectricThrottle", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ThrustLimiter::electric_throttle_hi() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_ElectricThrottleHi", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_electric_throttle_hi(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_ElectricThrottleHi", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ThrustLimiter::electric_throttle_lo() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_ElectricThrottleLo", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_electric_throttle_lo(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_ElectricThrottleLo", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ThrustLimiter::flameout_safety_pct() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_FlameoutSafetyPct", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_flameout_safety_pct(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_FlameoutSafetyPct", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ThrustLimiter::limit_acceleration() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_LimitAcceleration", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_limit_acceleration(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_LimitAcceleration", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ThrustLimiter::limit_dynamic_pressure() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_LimitDynamicPressure", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_limit_dynamic_pressure(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_LimitDynamicPressure", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ThrustLimiter::limit_throttle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_LimitThrottle", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_limit_throttle(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_LimitThrottle", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ThrustLimiter::limit_to_prevent_flameout() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_LimitToPreventFlameout", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_limit_to_prevent_flameout(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_LimitToPreventFlameout", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ThrustLimiter::limit_to_prevent_overheats() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_LimitToPreventOverheats", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_limit_to_prevent_overheats(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_LimitToPreventOverheats", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ThrustLimiter::limit_to_prevent_unstable_ignition() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_LimitToPreventUnstableIgnition", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_limit_to_prevent_unstable_ignition(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_LimitToPreventUnstableIgnition", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::LimitMode MechJeb::ThrustLimiter::limiter() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_Limiter", _args, ::krpc::Connection::Returns::value);
  MechJeb::LimitMode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool MechJeb::ThrustLimiter::limiter_min_throttle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_LimiterMinThrottle", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_limiter_min_throttle(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_LimiterMinThrottle", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::ThrustLimiter::manage_intakes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_ManageIntakes", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_manage_intakes(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_ManageIntakes", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ThrustLimiter::max_acceleration() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_MaxAcceleration", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_max_acceleration(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_MaxAcceleration", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ThrustLimiter::max_dynamic_pressure() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_MaxDynamicPressure", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_max_dynamic_pressure(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_MaxDynamicPressure", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ThrustLimiter::max_throttle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_MaxThrottle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_max_throttle(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_MaxThrottle", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::ThrustLimiter::min_throttle() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "ThrustLimiter_get_MinThrottle", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::ThrustLimiter::set_min_throttle(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "ThrustLimiter_set_MinThrottle", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::auto_rcs_ullaging_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_AutoRCSUllaging", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::differential_throttle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_DifferentialThrottle", _args));
}

inline ::krpc::Stream<MechJeb::DifferentialThrottleStatus> MechJeb::ThrustLimiter::differential_throttle_status_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::DifferentialThrottleStatus>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_DifferentialThrottleStatus", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::electric_throttle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_ElectricThrottle", _args));
}

inline ::krpc::Stream<double> MechJeb::ThrustLimiter::electric_throttle_hi_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_ElectricThrottleHi", _args));
}

inline ::krpc::Stream<double> MechJeb::ThrustLimiter::electric_throttle_lo_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_ElectricThrottleLo", _args));
}

inline ::krpc::Stream<double> MechJeb::ThrustLimiter::flameout_safety_pct_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_FlameoutSafetyPct", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::limit_acceleration_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitAcceleration", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::limit_dynamic_pressure_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitDynamicPressure", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::limit_throttle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitThrottle", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::limit_to_prevent_flameout_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitToPreventFlameout", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::limit_to_prevent_overheats_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitToPreventOverheats", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::limit_to_prevent_unstable_ignition_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitToPreventUnstableIgnition", _args));
}

inline ::krpc::Stream<MechJeb::LimitMode> MechJeb::ThrustLimiter::limiter_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::LimitMode>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_Limiter", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::limiter_min_throttle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimiterMinThrottle", _args));
}

inline ::krpc::Stream<bool> MechJeb::ThrustLimiter::manage_intakes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_ManageIntakes", _args));
}

inline ::krpc::Stream<double> MechJeb::ThrustLimiter::max_acceleration_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_MaxAcceleration", _args));
}

inline ::krpc::Stream<double> MechJeb::ThrustLimiter::max_dynamic_pressure_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_MaxDynamicPressure", _args));
}

inline ::krpc::Stream<double> MechJeb::ThrustLimiter::max_throttle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_MaxThrottle", _args));
}

inline ::krpc::Stream<double> MechJeb::ThrustLimiter::min_throttle_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "ThrustLimiter_get_MinThrottle", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::auto_rcs_ullaging_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_AutoRCSUllaging", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_auto_rcs_ullaging_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_AutoRCSUllaging", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::differential_throttle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_DifferentialThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_differential_throttle_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_DifferentialThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::differential_throttle_status_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_DifferentialThrottleStatus", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::electric_throttle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_ElectricThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_electric_throttle_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_ElectricThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::electric_throttle_hi_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_ElectricThrottleHi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_electric_throttle_hi_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_ElectricThrottleHi", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::electric_throttle_lo_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_ElectricThrottleLo", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_electric_throttle_lo_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_ElectricThrottleLo", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::flameout_safety_pct_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_FlameoutSafetyPct", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_flameout_safety_pct_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_FlameoutSafetyPct", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_acceleration_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitAcceleration", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_acceleration_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_LimitAcceleration", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_dynamic_pressure_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitDynamicPressure", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_dynamic_pressure_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_LimitDynamicPressure", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_throttle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_throttle_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_LimitThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_to_prevent_flameout_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitToPreventFlameout", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_to_prevent_flameout_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_LimitToPreventFlameout", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_to_prevent_overheats_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitToPreventOverheats", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_to_prevent_overheats_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_LimitToPreventOverheats", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_to_prevent_unstable_ignition_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimitToPreventUnstableIgnition", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_to_prevent_unstable_ignition_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_LimitToPreventUnstableIgnition", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limiter_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_Limiter", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limiter_min_throttle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_LimiterMinThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limiter_min_throttle_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_LimiterMinThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::manage_intakes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_ManageIntakes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_manage_intakes_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_ManageIntakes", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::max_acceleration_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_MaxAcceleration", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_max_acceleration_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_MaxAcceleration", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::max_dynamic_pressure_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_MaxDynamicPressure", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_max_dynamic_pressure_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_MaxDynamicPressure", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::max_throttle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_MaxThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_max_throttle_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_MaxThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::min_throttle_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_get_MinThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_min_throttle_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "ThrustLimiter_set_MinThrottle", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::auto_rcs_ullaging_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_AutoRCSUllaging");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_auto_rcs_ullaging_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_AutoRCSUllaging");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::differential_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_DifferentialThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_differential_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_DifferentialThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::differential_throttle_status_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_DifferentialThrottleStatus");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::electric_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_ElectricThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_electric_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_ElectricThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::electric_throttle_hi_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_ElectricThrottleHi");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_electric_throttle_hi_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_ElectricThrottleHi");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::electric_throttle_lo_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_ElectricThrottleLo");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_electric_throttle_lo_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_ElectricThrottleLo");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::flameout_safety_pct_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_FlameoutSafetyPct");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_flameout_safety_pct_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_FlameoutSafetyPct");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_acceleration_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_LimitAcceleration");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_acceleration_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_LimitAcceleration");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_dynamic_pressure_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_LimitDynamicPressure");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_dynamic_pressure_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_LimitDynamicPressure");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_LimitThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_LimitThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_to_prevent_flameout_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_LimitToPreventFlameout");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_to_prevent_flameout_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_LimitToPreventFlameout");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_to_prevent_overheats_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_LimitToPreventOverheats");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_to_prevent_overheats_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_LimitToPreventOverheats");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limit_to_prevent_unstable_ignition_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_LimitToPreventUnstableIgnition");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limit_to_prevent_unstable_ignition_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_LimitToPreventUnstableIgnition");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limiter_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_Limiter");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::limiter_min_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_LimiterMinThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_limiter_min_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_LimiterMinThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::manage_intakes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_ManageIntakes");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_manage_intakes_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_ManageIntakes");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::max_acceleration_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_MaxAcceleration");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_max_acceleration_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_MaxAcceleration");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::max_dynamic_pressure_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_MaxDynamicPressure");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_max_dynamic_pressure_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_MaxDynamicPressure");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::max_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_MaxThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_max_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_MaxThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::min_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_get_MinThrottle");
}

inline ::krpc::schema::ProcedureCall MechJeb::ThrustLimiter::set_min_throttle_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "ThrustLimiter_set_MinThrottle");
}

inline MechJeb::TimeSelector::TimeSelector():
  RemoteObject("MechJeb::TimeSelector") {}

inline MechJeb::TimeSelector::TimeSelector(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::TimeSelector", id) {}

inline double MechJeb::TimeSelector::circularize_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TimeSelector_get_CircularizeAltitude", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::TimeSelector::set_circularize_altitude(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "TimeSelector_set_CircularizeAltitude", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::TimeSelector::lead_time() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TimeSelector_get_LeadTime", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::TimeSelector::set_lead_time(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "TimeSelector_set_LeadTime", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TimeReference MechJeb::TimeSelector::time_reference() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "TimeSelector_get_TimeReference", _args, ::krpc::Connection::Returns::value);
  MechJeb::TimeReference _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::TimeSelector::set_time_reference(MechJeb::TimeReference value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "TimeSelector_set_TimeReference", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<double> MechJeb::TimeSelector::circularize_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "TimeSelector_get_CircularizeAltitude", _args));
}

inline ::krpc::Stream<double> MechJeb::TimeSelector::lead_time_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "TimeSelector_get_LeadTime", _args));
}

inline ::krpc::Stream<MechJeb::TimeReference> MechJeb::TimeSelector::time_reference_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TimeReference>(this->_connection, this->_connection.build_call("MechJeb", "TimeSelector_get_TimeReference", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::circularize_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TimeSelector_get_CircularizeAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::set_circularize_altitude_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "TimeSelector_set_CircularizeAltitude", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::lead_time_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TimeSelector_get_LeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::set_lead_time_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "TimeSelector_set_LeadTime", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::time_reference_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "TimeSelector_get_TimeReference", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::set_time_reference_call(MechJeb::TimeReference value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "TimeSelector_set_TimeReference", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::circularize_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TimeSelector_get_CircularizeAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::set_circularize_altitude_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TimeSelector_set_CircularizeAltitude");
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TimeSelector_get_LeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::set_lead_time_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TimeSelector_set_LeadTime");
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::time_reference_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TimeSelector_get_TimeReference");
}

inline ::krpc::schema::ProcedureCall MechJeb::TimeSelector::set_time_reference_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "TimeSelector_set_TimeReference");
}

inline MechJeb::Translatron::Translatron():
  RemoteObject("MechJeb::Translatron") {}

inline MechJeb::Translatron::Translatron(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::Translatron", id) {}

inline void MechJeb::Translatron::panic_switch() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("MechJeb", "Translatron_PanicSwitch", _args, ::krpc::Connection::Returns::value);
}

inline bool MechJeb::Translatron::kill_horizontal_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Translatron_get_KillHorizontalSpeed", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Translatron::set_kill_horizontal_speed(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Translatron_set_KillHorizontalSpeed", _args, ::krpc::Connection::Returns::value);
}

inline MechJeb::TranslatronMode MechJeb::Translatron::mode() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Translatron_get_Mode", _args, ::krpc::Connection::Returns::value);
  MechJeb::TranslatronMode _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Translatron::set_mode(MechJeb::TranslatronMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Translatron_set_Mode", _args, ::krpc::Connection::Returns::value);
}

inline double MechJeb::Translatron::translation_speed() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Translatron_get_TranslationSpeed", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void MechJeb::Translatron::set_translation_speed(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("MechJeb", "Translatron_set_TranslationSpeed", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> MechJeb::Translatron::panic_switch_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("MechJeb", "Translatron_PanicSwitch", _args));
}

inline ::krpc::Stream<bool> MechJeb::Translatron::kill_horizontal_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("MechJeb", "Translatron_get_KillHorizontalSpeed", _args));
}

inline ::krpc::Stream<MechJeb::TranslatronMode> MechJeb::Translatron::mode_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::TranslatronMode>(this->_connection, this->_connection.build_call("MechJeb", "Translatron_get_Mode", _args));
}

inline ::krpc::Stream<double> MechJeb::Translatron::translation_speed_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("MechJeb", "Translatron_get_TranslationSpeed", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::panic_switch_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Translatron_PanicSwitch", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::kill_horizontal_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Translatron_get_KillHorizontalSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::set_kill_horizontal_speed_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Translatron_set_KillHorizontalSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::mode_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Translatron_get_Mode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::set_mode_call(MechJeb::TranslatronMode value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Translatron_set_Mode", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::translation_speed_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Translatron_get_TranslationSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::set_translation_speed_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("MechJeb", "Translatron_set_TranslationSpeed", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::panic_switch_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Translatron_PanicSwitch");
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::kill_horizontal_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Translatron_get_KillHorizontalSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::set_kill_horizontal_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Translatron_set_KillHorizontalSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Translatron_get_Mode");
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::set_mode_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Translatron_set_Mode");
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::translation_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Translatron_get_TranslationSpeed");
}

inline ::krpc::schema::ProcedureCall MechJeb::Translatron::set_translation_speed_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Translatron_set_TranslationSpeed");
}

inline MechJeb::Utilities::Utilities():
  RemoteObject("MechJeb::Utilities") {}

inline MechJeb::Utilities::Utilities(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "MechJeb::Utilities", id) {}

inline MechJeb::DeployableController MechJeb::Utilities::antennas() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Utilities_get_Antennas", _args, ::krpc::Connection::Returns::value);
  MechJeb::DeployableController _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::DeployableController MechJeb::Utilities::solar_panels() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Utilities_get_SolarPanels", _args, ::krpc::Connection::Returns::value);
  MechJeb::DeployableController _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::Autostaging MechJeb::Utilities::staging() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Utilities_get_Staging", _args, ::krpc::Connection::Returns::value);
  MechJeb::Autostaging _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline MechJeb::ThrustLimiter MechJeb::Utilities::thrust() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("MechJeb", "Utilities_get_Thrust", _args, ::krpc::Connection::Returns::value);
  MechJeb::ThrustLimiter _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<MechJeb::DeployableController> MechJeb::Utilities::antennas_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::DeployableController>(this->_connection, this->_connection.build_call("MechJeb", "Utilities_get_Antennas", _args));
}

inline ::krpc::Stream<MechJeb::DeployableController> MechJeb::Utilities::solar_panels_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::DeployableController>(this->_connection, this->_connection.build_call("MechJeb", "Utilities_get_SolarPanels", _args));
}

inline ::krpc::Stream<MechJeb::Autostaging> MechJeb::Utilities::staging_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::Autostaging>(this->_connection, this->_connection.build_call("MechJeb", "Utilities_get_Staging", _args));
}

inline ::krpc::Stream<MechJeb::ThrustLimiter> MechJeb::Utilities::thrust_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<MechJeb::ThrustLimiter>(this->_connection, this->_connection.build_call("MechJeb", "Utilities_get_Thrust", _args));
}

inline ::krpc::schema::ProcedureCall MechJeb::Utilities::antennas_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Utilities_get_Antennas", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Utilities::solar_panels_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Utilities_get_SolarPanels", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Utilities::staging_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Utilities_get_Staging", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Utilities::thrust_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("MechJeb", "Utilities_get_Thrust", _args);
}

inline ::krpc::schema::ProcedureCall MechJeb::Utilities::antennas_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Utilities_get_Antennas");
}

inline ::krpc::schema::ProcedureCall MechJeb::Utilities::solar_panels_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Utilities_get_SolarPanels");
}

inline ::krpc::schema::ProcedureCall MechJeb::Utilities::staging_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Utilities_get_Staging");
}

inline ::krpc::schema::ProcedureCall MechJeb::Utilities::thrust_call_template() {
  return ::krpc::Connection::build_call("MechJeb", "Utilities_get_Thrust");
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
