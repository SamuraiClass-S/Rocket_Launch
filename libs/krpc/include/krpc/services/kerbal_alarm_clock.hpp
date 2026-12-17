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

class KerbalAlarmClock : public ::krpc::RemoteService {
 public:
  explicit KerbalAlarmClock(const ::krpc::Connection& connection);

  // Class forward declarations
  class Alarm;

  /**
   * The action performed by an alarm when it fires.
   */
  enum struct AlarmAction {
    /**
     * Don't do anything at all...
     */
    do_nothing = 0,
    /**
     * Don't do anything, and delete the alarm.
     */
    do_nothing_delete_when_passed = 1,
    /**
     * Drop out of time warp and display a message.
     */
    kill_warp = 2,
    /**
     * Drop out of time warp, without displaying a message.
     */
    kill_warp_only = 3,
    /**
     * Display a message, without affecting time warp.
     */
    message_only = 4,
    /**
     * Pause the game and display a message.
     */
    pause_game = 5,
    /**
     * A combination of actions configured in the Kerbal Alarm Clock user
     * interface that does not correspond to any of the other values.
     * Setting an alarm's action to this value has no effect.
     */
    custom = 6,
    /**
     * The alarm was converted from an older version of Kerbal Alarm Clock
     * and its action has not been set since.
     * Setting an alarm's action to this value has no effect.
     */
    converted = 7
  };

  /**
   * The type of an alarm.
   */
  enum struct AlarmType {
    /**
     * An alarm for a specific date/time or a specific period in the future.
     */
    raw = 0,
    /**
     * An alarm based on the next maneuver node on the current ships flight path.
     * This node will be stored and can be restored when you come back to the ship.
     */
    maneuver = 1,
    /**
     * See krpc::services::KerbalAlarmClock::AlarmType::maneuver.
     */
    maneuver_auto = 2,
    /**
     * An alarm for furthest part of the orbit from the planet.
     */
    apoapsis = 3,
    /**
     * An alarm for nearest part of the orbit from the planet.
     */
    periapsis = 4,
    /**
     * Ascending node for the targeted object, or equatorial ascending node.
     */
    ascending_node = 5,
    /**
     * Descending node for the targeted object, or equatorial descending node.
     */
    descending_node = 6,
    /**
     * An alarm based on the closest approach of this vessel to the targeted
     * vessel, some number of orbits into the future.
     */
    closest = 7,
    /**
     * An alarm based on the expiry or deadline of contracts in career modes.
     */
    contract = 8,
    /**
     * See krpc::services::KerbalAlarmClock::AlarmType::contract.
     */
    contract_auto = 9,
    /**
     * An alarm that is attached to a crew member.
     */
    crew = 10,
    /**
     * An alarm that is triggered when a selected target comes within a chosen distance.
     */
    distance = 11,
    /**
     * An alarm based on the time in the "Earth" alternative Universe (aka the Real World).
     */
    earth_time = 12,
    /**
     * An alarm that fires as your landed craft passes under the orbit of your target.
     */
    launch_rendevous = 13,
    /**
     * An alarm manually based on when the next SOI point is on the flight path
     * or set to continually monitor the active flight path and add alarms as it
     * detects SOI changes.
     */
    soi_change = 14,
    /**
     * See krpc::services::KerbalAlarmClock::AlarmType::soi_change.
     */
    soi_change_auto = 15,
    /**
     * An alarm based on Interplanetary Transfer Phase Angles, i.e. when should
     * I launch to planet X? Based on Kosmo Not's post and used in Olex's
     * Calculator.
     */
    transfer = 16,
    /**
     * See krpc::services::KerbalAlarmClock::AlarmType::transfer.
     */
    transfer_modelled = 17,
    /**
     * An alarm for when a science lab has finished processing data.
     */
    science_lab = 18
  };

  /**
   * Get the alarm with the given name, or `null`
   * if no alarms have that name. If more than one alarm has the name,
   * only returns one of them.
   * @param name Name of the alarm to search for.
   */
  std::optional<KerbalAlarmClock::Alarm> alarm_with_name(std::string name);

  /**
   * Get a list of alarms of the specified type.
   * @param type Type of alarm to return.
   */
  std::vector<KerbalAlarmClock::Alarm> alarms_with_type(KerbalAlarmClock::AlarmType type);

  /**
   * Create a new alarm and return it.
   * @param type Type of the new alarm.
   * @param name Name of the new alarm.
   * @param ut Time at which the new alarm should trigger.
   */
  KerbalAlarmClock::Alarm create_alarm(KerbalAlarmClock::AlarmType type, std::string name, double ut);

  /**
   * A list of all the alarms.
   */
  std::vector<KerbalAlarmClock::Alarm> alarms();

  /**
   * Whether Kerbal Alarm Clock is available.
   */
  bool available();

  ::krpc::Stream<std::optional<KerbalAlarmClock::Alarm>> alarm_with_name_stream(std::string name);

  ::krpc::Stream<std::vector<KerbalAlarmClock::Alarm>> alarms_with_type_stream(KerbalAlarmClock::AlarmType type);

  ::krpc::Stream<KerbalAlarmClock::Alarm> create_alarm_stream(KerbalAlarmClock::AlarmType type, std::string name, double ut);

  ::krpc::Stream<std::vector<KerbalAlarmClock::Alarm>> alarms_stream();

  ::krpc::Stream<bool> available_stream();

  ::krpc::schema::ProcedureCall alarm_with_name_call(std::string name);

  ::krpc::schema::ProcedureCall alarms_with_type_call(KerbalAlarmClock::AlarmType type);

  ::krpc::schema::ProcedureCall create_alarm_call(KerbalAlarmClock::AlarmType type, std::string name, double ut);

  ::krpc::schema::ProcedureCall alarms_call();

  ::krpc::schema::ProcedureCall available_call();

  static ::krpc::schema::ProcedureCall alarm_with_name_call_template();

  static ::krpc::schema::ProcedureCall alarms_with_type_call_template();

  static ::krpc::schema::ProcedureCall create_alarm_call_template();

  static ::krpc::schema::ProcedureCall alarms_call_template();

  static ::krpc::schema::ProcedureCall available_call_template();

  /**
   * Represents an alarm. Obtained by calling
   * krpc::services::KerbalAlarmClock::alarms(),
   * krpc::services::KerbalAlarmClock::alarm_with_name() or
   * krpc::services::KerbalAlarmClock::alarms_with_type().
   */
  class Alarm : public ::krpc::RemoteObject<Alarm> {
   public:
    Alarm();
    Alarm(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Removes the alarm. Any further use of this object throws an exception.
     *
     * Any further use of this object throws an exception.
     */
    void remove();

    /**
     * The action that the alarm triggers.
     *
     * An alarm that plays a sound has the action krpc::services::KerbalAlarmClock::AlarmAction::custom.
     * See krpc::services::KerbalAlarmClock::Alarm::play_sound().
     */
    KerbalAlarmClock::AlarmAction action();

    /**
     * The action that the alarm triggers.
     *
     * An alarm that plays a sound has the action krpc::services::KerbalAlarmClock::AlarmAction::custom.
     * See krpc::services::KerbalAlarmClock::Alarm::play_sound().
     */
    void set_action(KerbalAlarmClock::AlarmAction value);

    /**
     * Whether the alarm is enabled. A disabled alarm does not fire.
     */
    bool enabled();

    /**
     * Whether the alarm is enabled. A disabled alarm does not fire.
     */
    void set_enabled(bool value);

    /**
     * The unique identifier for the alarm.
     */
    std::string id();

    /**
     * The number of seconds before the event that the alarm will fire.
     */
    double margin();

    /**
     * The number of seconds before the event that the alarm will fire.
     */
    void set_margin(double value);

    /**
     * The short name of the alarm.
     */
    std::string name();

    /**
     * The short name of the alarm.
     */
    void set_name(std::string value);

    /**
     * The long description of the alarm.
     */
    std::string notes();

    /**
     * The long description of the alarm.
     */
    void set_notes(std::string value);

    /**
     * Whether the alarm plays a sound when it fires.
     *
     * An alarm that plays a sound has the action krpc::services::KerbalAlarmClock::AlarmAction::custom.
     * Setting krpc::services::KerbalAlarmClock::Alarm::action() to any other value turns the sound off.
     */
    bool play_sound();

    /**
     * Whether the alarm plays a sound when it fires.
     *
     * An alarm that plays a sound has the action krpc::services::KerbalAlarmClock::AlarmAction::custom.
     * Setting krpc::services::KerbalAlarmClock::Alarm::action() to any other value turns the sound off.
     */
    void set_play_sound(bool value);

    /**
     * The number of seconds until the alarm will fire.
     */
    double remaining();

    /**
     * Whether the alarm will be repeated after it has fired.
     * Only has an effect for alarm types that support repeating
     * (see krpc::services::KerbalAlarmClock::Alarm::supports_repeat()).
     */
    bool repeat();

    /**
     * Whether the alarm will be repeated after it has fired.
     * Only has an effect for alarm types that support repeating
     * (see krpc::services::KerbalAlarmClock::Alarm::supports_repeat()).
     */
    void set_repeat(bool value);

    /**
     * The time delay to automatically create an alarm after it has fired.
     * Only has an effect for alarm types that support a repeat period
     * (see krpc::services::KerbalAlarmClock::Alarm::supports_repeat_period()).
     */
    double repeat_period();

    /**
     * The time delay to automatically create an alarm after it has fired.
     * Only has an effect for alarm types that support a repeat period
     * (see krpc::services::KerbalAlarmClock::Alarm::supports_repeat_period()).
     */
    void set_repeat_period(double value);

    /**
     * Whether this alarm's type supports repeating
     * (see krpc::services::KerbalAlarmClock::Alarm::repeat()).
     */
    bool supports_repeat();

    /**
     * Whether this alarm's type supports a repeat period
     * (see krpc::services::KerbalAlarmClock::Alarm::repeat_period()).
     */
    bool supports_repeat_period();

    /**
     * The time at which the alarm will fire.
     */
    double time();

    /**
     * The time at which the alarm will fire.
     */
    void set_time(double value);

    /**
     * Whether the alarm has fired. Remains true once the alarm has fired;
     * stream this or use it in an event expression to react to the alarm
     * firing.
     */
    bool triggered();

    /**
     * The type of the alarm.
     */
    KerbalAlarmClock::AlarmType type();

    /**
     * The vessel that the alarm is attached to.
     */
    SpaceCenter::Vessel vessel();

    /**
     * The vessel that the alarm is attached to.
     */
    void set_vessel(SpaceCenter::Vessel value);

    /**
     * The celestial body the vessel is departing from.
     */
    SpaceCenter::CelestialBody xfer_origin_body();

    /**
     * The celestial body the vessel is departing from.
     */
    void set_xfer_origin_body(SpaceCenter::CelestialBody value);

    /**
     * The celestial body the vessel is arriving at.
     */
    SpaceCenter::CelestialBody xfer_target_body();

    /**
     * The celestial body the vessel is arriving at.
     */
    void set_xfer_target_body(SpaceCenter::CelestialBody value);

    ::krpc::Stream<void> remove_stream();

    ::krpc::Stream<KerbalAlarmClock::AlarmAction> action_stream();

    ::krpc::Stream<bool> enabled_stream();

    ::krpc::Stream<std::string> id_stream();

    ::krpc::Stream<double> margin_stream();

    ::krpc::Stream<std::string> name_stream();

    ::krpc::Stream<std::string> notes_stream();

    ::krpc::Stream<bool> play_sound_stream();

    ::krpc::Stream<double> remaining_stream();

    ::krpc::Stream<bool> repeat_stream();

    ::krpc::Stream<double> repeat_period_stream();

    ::krpc::Stream<bool> supports_repeat_stream();

    ::krpc::Stream<bool> supports_repeat_period_stream();

    ::krpc::Stream<double> time_stream();

    ::krpc::Stream<bool> triggered_stream();

    ::krpc::Stream<KerbalAlarmClock::AlarmType> type_stream();

    ::krpc::Stream<SpaceCenter::Vessel> vessel_stream();

    ::krpc::Stream<SpaceCenter::CelestialBody> xfer_origin_body_stream();

    ::krpc::Stream<SpaceCenter::CelestialBody> xfer_target_body_stream();

    ::krpc::schema::ProcedureCall remove_call();

    ::krpc::schema::ProcedureCall action_call();

    ::krpc::schema::ProcedureCall set_action_call(KerbalAlarmClock::AlarmAction value);

    ::krpc::schema::ProcedureCall enabled_call();

    ::krpc::schema::ProcedureCall set_enabled_call(bool value);

    ::krpc::schema::ProcedureCall id_call();

    ::krpc::schema::ProcedureCall margin_call();

    ::krpc::schema::ProcedureCall set_margin_call(double value);

    ::krpc::schema::ProcedureCall name_call();

    ::krpc::schema::ProcedureCall set_name_call(std::string value);

    ::krpc::schema::ProcedureCall notes_call();

    ::krpc::schema::ProcedureCall set_notes_call(std::string value);

    ::krpc::schema::ProcedureCall play_sound_call();

    ::krpc::schema::ProcedureCall set_play_sound_call(bool value);

    ::krpc::schema::ProcedureCall remaining_call();

    ::krpc::schema::ProcedureCall repeat_call();

    ::krpc::schema::ProcedureCall set_repeat_call(bool value);

    ::krpc::schema::ProcedureCall repeat_period_call();

    ::krpc::schema::ProcedureCall set_repeat_period_call(double value);

    ::krpc::schema::ProcedureCall supports_repeat_call();

    ::krpc::schema::ProcedureCall supports_repeat_period_call();

    ::krpc::schema::ProcedureCall time_call();

    ::krpc::schema::ProcedureCall set_time_call(double value);

    ::krpc::schema::ProcedureCall triggered_call();

    ::krpc::schema::ProcedureCall type_call();

    ::krpc::schema::ProcedureCall vessel_call();

    ::krpc::schema::ProcedureCall set_vessel_call(SpaceCenter::Vessel value);

    ::krpc::schema::ProcedureCall xfer_origin_body_call();

    ::krpc::schema::ProcedureCall set_xfer_origin_body_call(SpaceCenter::CelestialBody value);

    ::krpc::schema::ProcedureCall xfer_target_body_call();

    ::krpc::schema::ProcedureCall set_xfer_target_body_call(SpaceCenter::CelestialBody value);

    static ::krpc::schema::ProcedureCall remove_call_template();

    static ::krpc::schema::ProcedureCall action_call_template();

    static ::krpc::schema::ProcedureCall set_action_call_template();

    static ::krpc::schema::ProcedureCall enabled_call_template();

    static ::krpc::schema::ProcedureCall set_enabled_call_template();

    static ::krpc::schema::ProcedureCall id_call_template();

    static ::krpc::schema::ProcedureCall margin_call_template();

    static ::krpc::schema::ProcedureCall set_margin_call_template();

    static ::krpc::schema::ProcedureCall name_call_template();

    static ::krpc::schema::ProcedureCall set_name_call_template();

    static ::krpc::schema::ProcedureCall notes_call_template();

    static ::krpc::schema::ProcedureCall set_notes_call_template();

    static ::krpc::schema::ProcedureCall play_sound_call_template();

    static ::krpc::schema::ProcedureCall set_play_sound_call_template();

    static ::krpc::schema::ProcedureCall remaining_call_template();

    static ::krpc::schema::ProcedureCall repeat_call_template();

    static ::krpc::schema::ProcedureCall set_repeat_call_template();

    static ::krpc::schema::ProcedureCall repeat_period_call_template();

    static ::krpc::schema::ProcedureCall set_repeat_period_call_template();

    static ::krpc::schema::ProcedureCall supports_repeat_call_template();

    static ::krpc::schema::ProcedureCall supports_repeat_period_call_template();

    static ::krpc::schema::ProcedureCall time_call_template();

    static ::krpc::schema::ProcedureCall set_time_call_template();

    static ::krpc::schema::ProcedureCall triggered_call_template();

    static ::krpc::schema::ProcedureCall type_call_template();

    static ::krpc::schema::ProcedureCall vessel_call_template();

    static ::krpc::schema::ProcedureCall set_vessel_call_template();

    static ::krpc::schema::ProcedureCall xfer_origin_body_call_template();

    static ::krpc::schema::ProcedureCall set_xfer_origin_body_call_template();

    static ::krpc::schema::ProcedureCall xfer_target_body_call_template();

    static ::krpc::schema::ProcedureCall set_xfer_target_body_call_template();
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::KerbalAlarmClock::AlarmAction& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::KerbalAlarmClock::AlarmType& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::KerbalAlarmClock::AlarmAction& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::KerbalAlarmClock::AlarmAction>(x);
  }

  inline void decode(services::KerbalAlarmClock::AlarmType& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::KerbalAlarmClock::AlarmType>(x);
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

inline KerbalAlarmClock::KerbalAlarmClock(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline std::optional<KerbalAlarmClock::Alarm> KerbalAlarmClock::alarm_with_name(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(name));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "AlarmWithName", _args, ::krpc::Connection::Returns::value);
  std::optional<KerbalAlarmClock::Alarm> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<KerbalAlarmClock::Alarm> KerbalAlarmClock::alarms_with_type(KerbalAlarmClock::AlarmType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(type));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "AlarmsWithType", _args, ::krpc::Connection::Returns::value);
  std::vector<KerbalAlarmClock::Alarm> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline KerbalAlarmClock::Alarm KerbalAlarmClock::create_alarm(KerbalAlarmClock::AlarmType type, std::string name, double ut) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(type));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(ut));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "CreateAlarm", _args, ::krpc::Connection::Returns::value);
  KerbalAlarmClock::Alarm _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<KerbalAlarmClock::Alarm> KerbalAlarmClock::alarms() {
  auto _data = this->_connection.invoke("KerbalAlarmClock", "get_Alarms", {}, ::krpc::Connection::Returns::value);
  std::vector<KerbalAlarmClock::Alarm> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool KerbalAlarmClock::available() {
  auto _data = this->_connection.invoke("KerbalAlarmClock", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::optional<KerbalAlarmClock::Alarm>> KerbalAlarmClock::alarm_with_name_stream(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(name));
  return ::krpc::Stream<std::optional<KerbalAlarmClock::Alarm>>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "AlarmWithName", _args));
}

inline ::krpc::Stream<std::vector<KerbalAlarmClock::Alarm>> KerbalAlarmClock::alarms_with_type_stream(KerbalAlarmClock::AlarmType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(type));
  return ::krpc::Stream<std::vector<KerbalAlarmClock::Alarm>>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "AlarmsWithType", _args));
}

inline ::krpc::Stream<KerbalAlarmClock::Alarm> KerbalAlarmClock::create_alarm_stream(KerbalAlarmClock::AlarmType type, std::string name, double ut) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(type));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(ut));
  return ::krpc::Stream<KerbalAlarmClock::Alarm>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "CreateAlarm", _args));
}

inline ::krpc::Stream<std::vector<KerbalAlarmClock::Alarm>> KerbalAlarmClock::alarms_stream() {
  return ::krpc::Stream<std::vector<KerbalAlarmClock::Alarm>>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "get_Alarms"));
}

inline ::krpc::Stream<bool> KerbalAlarmClock::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "get_Available"));
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::alarm_with_name_call(std::string name) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(name));
  return this->_connection.build_call("KerbalAlarmClock", "AlarmWithName", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::alarms_with_type_call(KerbalAlarmClock::AlarmType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(type));
  return this->_connection.build_call("KerbalAlarmClock", "AlarmsWithType", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::create_alarm_call(KerbalAlarmClock::AlarmType type, std::string name, double ut) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(type));
  _args.push_back(encoder::encode_arg(name));
  _args.push_back(encoder::encode_arg(ut));
  return this->_connection.build_call("KerbalAlarmClock", "CreateAlarm", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::alarms_call() {
  return this->_connection.build_call("KerbalAlarmClock", "get_Alarms");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::available_call() {
  return this->_connection.build_call("KerbalAlarmClock", "get_Available");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::alarm_with_name_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "AlarmWithName");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::alarms_with_type_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "AlarmsWithType");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::create_alarm_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "CreateAlarm");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::alarms_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "get_Alarms");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::available_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "get_Available");
}

inline KerbalAlarmClock::Alarm::Alarm():
  RemoteObject("KerbalAlarmClock::Alarm") {}

inline KerbalAlarmClock::Alarm::Alarm(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "KerbalAlarmClock::Alarm", id) {}

inline void KerbalAlarmClock::Alarm::remove() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_Remove", _args, ::krpc::Connection::Returns::value);
}

inline KerbalAlarmClock::AlarmAction KerbalAlarmClock::Alarm::action() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Action", _args, ::krpc::Connection::Returns::value);
  KerbalAlarmClock::AlarmAction _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_action(KerbalAlarmClock::AlarmAction value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_Action", _args, ::krpc::Connection::Returns::value);
}

inline bool KerbalAlarmClock::Alarm::enabled() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Enabled", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_enabled(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_Enabled", _args, ::krpc::Connection::Returns::value);
}

inline std::string KerbalAlarmClock::Alarm::id() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_ID", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double KerbalAlarmClock::Alarm::margin() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Margin", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_margin(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_Margin", _args, ::krpc::Connection::Returns::value);
}

inline std::string KerbalAlarmClock::Alarm::name() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Name", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_name(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_Name", _args, ::krpc::Connection::Returns::value);
}

inline std::string KerbalAlarmClock::Alarm::notes() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Notes", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_notes(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_Notes", _args, ::krpc::Connection::Returns::value);
}

inline bool KerbalAlarmClock::Alarm::play_sound() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_PlaySound", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_play_sound(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_PlaySound", _args, ::krpc::Connection::Returns::value);
}

inline double KerbalAlarmClock::Alarm::remaining() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Remaining", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool KerbalAlarmClock::Alarm::repeat() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Repeat", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_repeat(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_Repeat", _args, ::krpc::Connection::Returns::value);
}

inline double KerbalAlarmClock::Alarm::repeat_period() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_RepeatPeriod", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_repeat_period(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_RepeatPeriod", _args, ::krpc::Connection::Returns::value);
}

inline bool KerbalAlarmClock::Alarm::supports_repeat() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_SupportsRepeat", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool KerbalAlarmClock::Alarm::supports_repeat_period() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_SupportsRepeatPeriod", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double KerbalAlarmClock::Alarm::time() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Time", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_time(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_Time", _args, ::krpc::Connection::Returns::value);
}

inline bool KerbalAlarmClock::Alarm::triggered() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Triggered", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline KerbalAlarmClock::AlarmType KerbalAlarmClock::Alarm::type() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Type", _args, ::krpc::Connection::Returns::value);
  KerbalAlarmClock::AlarmType _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Vessel KerbalAlarmClock::Alarm::vessel() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_Vessel", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Vessel _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_vessel(SpaceCenter::Vessel value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_Vessel", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::CelestialBody KerbalAlarmClock::Alarm::xfer_origin_body() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_XferOriginBody", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::CelestialBody _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_xfer_origin_body(SpaceCenter::CelestialBody value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_XferOriginBody", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::CelestialBody KerbalAlarmClock::Alarm::xfer_target_body() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("KerbalAlarmClock", "Alarm_get_XferTargetBody", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::CelestialBody _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void KerbalAlarmClock::Alarm::set_xfer_target_body(SpaceCenter::CelestialBody value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("KerbalAlarmClock", "Alarm_set_XferTargetBody", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<void> KerbalAlarmClock::Alarm::remove_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<void>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_Remove", _args));
}

inline ::krpc::Stream<KerbalAlarmClock::AlarmAction> KerbalAlarmClock::Alarm::action_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<KerbalAlarmClock::AlarmAction>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Action", _args));
}

inline ::krpc::Stream<bool> KerbalAlarmClock::Alarm::enabled_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Enabled", _args));
}

inline ::krpc::Stream<std::string> KerbalAlarmClock::Alarm::id_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_ID", _args));
}

inline ::krpc::Stream<double> KerbalAlarmClock::Alarm::margin_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Margin", _args));
}

inline ::krpc::Stream<std::string> KerbalAlarmClock::Alarm::name_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Name", _args));
}

inline ::krpc::Stream<std::string> KerbalAlarmClock::Alarm::notes_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Notes", _args));
}

inline ::krpc::Stream<bool> KerbalAlarmClock::Alarm::play_sound_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_PlaySound", _args));
}

inline ::krpc::Stream<double> KerbalAlarmClock::Alarm::remaining_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Remaining", _args));
}

inline ::krpc::Stream<bool> KerbalAlarmClock::Alarm::repeat_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Repeat", _args));
}

inline ::krpc::Stream<double> KerbalAlarmClock::Alarm::repeat_period_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_RepeatPeriod", _args));
}

inline ::krpc::Stream<bool> KerbalAlarmClock::Alarm::supports_repeat_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_SupportsRepeat", _args));
}

inline ::krpc::Stream<bool> KerbalAlarmClock::Alarm::supports_repeat_period_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_SupportsRepeatPeriod", _args));
}

inline ::krpc::Stream<double> KerbalAlarmClock::Alarm::time_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Time", _args));
}

inline ::krpc::Stream<bool> KerbalAlarmClock::Alarm::triggered_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Triggered", _args));
}

inline ::krpc::Stream<KerbalAlarmClock::AlarmType> KerbalAlarmClock::Alarm::type_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<KerbalAlarmClock::AlarmType>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Type", _args));
}

inline ::krpc::Stream<SpaceCenter::Vessel> KerbalAlarmClock::Alarm::vessel_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Vessel>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Vessel", _args));
}

inline ::krpc::Stream<SpaceCenter::CelestialBody> KerbalAlarmClock::Alarm::xfer_origin_body_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::CelestialBody>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_XferOriginBody", _args));
}

inline ::krpc::Stream<SpaceCenter::CelestialBody> KerbalAlarmClock::Alarm::xfer_target_body_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::CelestialBody>(this->_connection, this->_connection.build_call("KerbalAlarmClock", "Alarm_get_XferTargetBody", _args));
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::remove_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_Remove", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::action_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Action", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_action_call(KerbalAlarmClock::AlarmAction value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_Action", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::enabled_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_enabled_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_Enabled", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::id_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_ID", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::margin_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Margin", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_margin_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_Margin", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::name_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Name", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_name_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_Name", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::notes_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Notes", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_notes_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_Notes", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::play_sound_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_PlaySound", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_play_sound_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_PlaySound", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::remaining_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Remaining", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::repeat_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Repeat", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_repeat_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_Repeat", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::repeat_period_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_RepeatPeriod", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_repeat_period_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_RepeatPeriod", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::supports_repeat_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_SupportsRepeat", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::supports_repeat_period_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_SupportsRepeatPeriod", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::time_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Time", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_time_call(double value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_Time", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::triggered_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Triggered", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::type_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Type", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::vessel_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_Vessel", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_vessel_call(SpaceCenter::Vessel value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_Vessel", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::xfer_origin_body_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_XferOriginBody", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_xfer_origin_body_call(SpaceCenter::CelestialBody value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_XferOriginBody", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::xfer_target_body_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_get_XferTargetBody", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_xfer_target_body_call(SpaceCenter::CelestialBody value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("KerbalAlarmClock", "Alarm_set_XferTargetBody", _args);
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::remove_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_Remove");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::action_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Action");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_action_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_Action");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::enabled_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Enabled");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_enabled_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_Enabled");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::id_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_ID");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::margin_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Margin");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_margin_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_Margin");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::name_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Name");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_name_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_Name");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::notes_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Notes");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_notes_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_Notes");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::play_sound_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_PlaySound");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_play_sound_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_PlaySound");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::remaining_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Remaining");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::repeat_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Repeat");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_repeat_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_Repeat");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::repeat_period_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_RepeatPeriod");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_repeat_period_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_RepeatPeriod");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::supports_repeat_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_SupportsRepeat");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::supports_repeat_period_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_SupportsRepeatPeriod");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::time_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Time");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_time_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_Time");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::triggered_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Triggered");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::type_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Type");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::vessel_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_Vessel");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_vessel_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_Vessel");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::xfer_origin_body_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_XferOriginBody");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_xfer_origin_body_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_XferOriginBody");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::xfer_target_body_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_get_XferTargetBody");
}

inline ::krpc::schema::ProcedureCall KerbalAlarmClock::Alarm::set_xfer_target_body_call_template() {
  return ::krpc::Connection::build_call("KerbalAlarmClock", "Alarm_set_XferTargetBody");
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
