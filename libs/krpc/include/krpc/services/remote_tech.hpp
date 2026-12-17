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

class RemoteTech : public ::krpc::RemoteService {
 public:
  explicit RemoteTech(const ::krpc::Connection& connection);

  // Class forward declarations
  class Antenna;
  class Comms;

  /**
   * The type of object an antenna is targetting.
   * See krpc::services::RemoteTech::Antenna::target().
   */
  enum struct Target {
    /**
     * The active vessel.
     */
    active_vessel = 0,
    /**
     * A celestial body.
     */
    celestial_body = 1,
    /**
     * A ground station.
     */
    ground_station = 2,
    /**
     * A specific vessel.
     */
    vessel = 3,
    /**
     * No target.
     */
    none = 4
  };

  /**
   * Get the antenna object for a particular part.
   */
  RemoteTech::Antenna antenna(SpaceCenter::Part part);

  /**
   * Get a communications object, representing the communication capability of a particular vessel.
   */
  RemoteTech::Comms comms(SpaceCenter::Vessel vessel);

  /**
   * Whether RemoteTech is installed.
   */
  bool available();

  /**
   * The names of the ground stations.
   */
  std::vector<std::string> ground_stations();

  ::krpc::Stream<RemoteTech::Antenna> antenna_stream(SpaceCenter::Part part);

  ::krpc::Stream<RemoteTech::Comms> comms_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<bool> available_stream();

  ::krpc::Stream<std::vector<std::string>> ground_stations_stream();

  ::krpc::schema::ProcedureCall antenna_call(SpaceCenter::Part part);

  ::krpc::schema::ProcedureCall comms_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall available_call();

  ::krpc::schema::ProcedureCall ground_stations_call();

  static ::krpc::schema::ProcedureCall antenna_call_template();

  static ::krpc::schema::ProcedureCall comms_call_template();

  static ::krpc::schema::ProcedureCall available_call_template();

  static ::krpc::schema::ProcedureCall ground_stations_call_template();

  /**
   * A RemoteTech antenna. Obtained by calling krpc::services::RemoteTech::Comms::antennas() or krpc::services::RemoteTech::antenna().
   */
  class Antenna : public ::krpc::RemoteObject<Antenna> {
   public:
    Antenna();
    Antenna(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Whether the antenna has a connection.
     */
    bool has_connection();

    /**
     * Get the part containing this antenna.
     */
    SpaceCenter::Part part();

    /**
     * The object that the antenna is targetting.
     * This property can be used to set the target to krpc::services::RemoteTech::Target::none or krpc::services::RemoteTech::Target::active_vessel.
     * To set the target to a celestial body, ground station or vessel see krpc::services::RemoteTech::Antenna::target_body(),
     * krpc::services::RemoteTech::Antenna::target_ground_station() and krpc::services::RemoteTech::Antenna::target_vessel().
     */
    RemoteTech::Target target();

    /**
     * The object that the antenna is targetting.
     * This property can be used to set the target to krpc::services::RemoteTech::Target::none or krpc::services::RemoteTech::Target::active_vessel.
     * To set the target to a celestial body, ground station or vessel see krpc::services::RemoteTech::Antenna::target_body(),
     * krpc::services::RemoteTech::Antenna::target_ground_station() and krpc::services::RemoteTech::Antenna::target_vessel().
     */
    void set_target(RemoteTech::Target value);

    /**
     * The celestial body the antenna is targetting.
     */
    SpaceCenter::CelestialBody target_body();

    /**
     * The celestial body the antenna is targetting.
     */
    void set_target_body(SpaceCenter::CelestialBody value);

    /**
     * The ground station the antenna is targetting.
     */
    std::string target_ground_station();

    /**
     * The ground station the antenna is targetting.
     */
    void set_target_ground_station(std::string value);

    /**
     * The vessel the antenna is targetting.
     */
    SpaceCenter::Vessel target_vessel();

    /**
     * The vessel the antenna is targetting.
     */
    void set_target_vessel(SpaceCenter::Vessel value);

    ::krpc::Stream<bool> has_connection_stream();

    ::krpc::Stream<SpaceCenter::Part> part_stream();

    ::krpc::Stream<RemoteTech::Target> target_stream();

    ::krpc::Stream<SpaceCenter::CelestialBody> target_body_stream();

    ::krpc::Stream<std::string> target_ground_station_stream();

    ::krpc::Stream<SpaceCenter::Vessel> target_vessel_stream();

    ::krpc::schema::ProcedureCall has_connection_call();

    ::krpc::schema::ProcedureCall part_call();

    ::krpc::schema::ProcedureCall target_call();

    ::krpc::schema::ProcedureCall set_target_call(RemoteTech::Target value);

    ::krpc::schema::ProcedureCall target_body_call();

    ::krpc::schema::ProcedureCall set_target_body_call(SpaceCenter::CelestialBody value);

    ::krpc::schema::ProcedureCall target_ground_station_call();

    ::krpc::schema::ProcedureCall set_target_ground_station_call(std::string value);

    ::krpc::schema::ProcedureCall target_vessel_call();

    ::krpc::schema::ProcedureCall set_target_vessel_call(SpaceCenter::Vessel value);

    static ::krpc::schema::ProcedureCall has_connection_call_template();

    static ::krpc::schema::ProcedureCall part_call_template();

    static ::krpc::schema::ProcedureCall target_call_template();

    static ::krpc::schema::ProcedureCall set_target_call_template();

    static ::krpc::schema::ProcedureCall target_body_call_template();

    static ::krpc::schema::ProcedureCall set_target_body_call_template();

    static ::krpc::schema::ProcedureCall target_ground_station_call_template();

    static ::krpc::schema::ProcedureCall set_target_ground_station_call_template();

    static ::krpc::schema::ProcedureCall target_vessel_call_template();

    static ::krpc::schema::ProcedureCall set_target_vessel_call_template();
  };

  /**
   * Communications for a vessel.
   */
  class Comms : public ::krpc::RemoteObject<Comms> {
   public:
    Comms();
    Comms(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The signal delay between the this vessel and another vessel, in seconds.
     * @param other
     */
    double signal_delay_to_vessel(SpaceCenter::Vessel other);

    /**
     * The antennas for this vessel.
     */
    std::vector<RemoteTech::Antenna> antennas();

    /**
     * Whether the vessel has any connection.
     */
    bool has_connection();

    /**
     * Whether the vessel has a connection to a ground station.
     */
    bool has_connection_to_ground_station();

    /**
     * Whether the vessel has a flight computer on board.
     */
    bool has_flight_computer();

    /**
     * Whether the vessel can be controlled locally.
     */
    bool has_local_control();

    /**
     * The shortest signal delay to the vessel, in seconds.
     */
    double signal_delay();

    /**
     * The signal delay between the vessel and the closest ground station, in seconds.
     */
    double signal_delay_to_ground_station();

    /**
     * Get the vessel.
     */
    SpaceCenter::Vessel vessel();

    ::krpc::Stream<double> signal_delay_to_vessel_stream(SpaceCenter::Vessel other);

    ::krpc::Stream<std::vector<RemoteTech::Antenna>> antennas_stream();

    ::krpc::Stream<bool> has_connection_stream();

    ::krpc::Stream<bool> has_connection_to_ground_station_stream();

    ::krpc::Stream<bool> has_flight_computer_stream();

    ::krpc::Stream<bool> has_local_control_stream();

    ::krpc::Stream<double> signal_delay_stream();

    ::krpc::Stream<double> signal_delay_to_ground_station_stream();

    ::krpc::Stream<SpaceCenter::Vessel> vessel_stream();

    ::krpc::schema::ProcedureCall signal_delay_to_vessel_call(SpaceCenter::Vessel other);

    ::krpc::schema::ProcedureCall antennas_call();

    ::krpc::schema::ProcedureCall has_connection_call();

    ::krpc::schema::ProcedureCall has_connection_to_ground_station_call();

    ::krpc::schema::ProcedureCall has_flight_computer_call();

    ::krpc::schema::ProcedureCall has_local_control_call();

    ::krpc::schema::ProcedureCall signal_delay_call();

    ::krpc::schema::ProcedureCall signal_delay_to_ground_station_call();

    ::krpc::schema::ProcedureCall vessel_call();

    static ::krpc::schema::ProcedureCall signal_delay_to_vessel_call_template();

    static ::krpc::schema::ProcedureCall antennas_call_template();

    static ::krpc::schema::ProcedureCall has_connection_call_template();

    static ::krpc::schema::ProcedureCall has_connection_to_ground_station_call_template();

    static ::krpc::schema::ProcedureCall has_flight_computer_call_template();

    static ::krpc::schema::ProcedureCall has_local_control_call_template();

    static ::krpc::schema::ProcedureCall signal_delay_call_template();

    static ::krpc::schema::ProcedureCall signal_delay_to_ground_station_call_template();

    static ::krpc::schema::ProcedureCall vessel_call_template();
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::RemoteTech::Target& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::RemoteTech::Target& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::RemoteTech::Target>(x);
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

inline RemoteTech::RemoteTech(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline RemoteTech::Antenna RemoteTech::antenna(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  auto _data = this->_connection.invoke("RemoteTech", "Antenna", _args, ::krpc::Connection::Returns::value);
  RemoteTech::Antenna _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline RemoteTech::Comms RemoteTech::comms(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("RemoteTech", "Comms", _args, ::krpc::Connection::Returns::value);
  RemoteTech::Comms _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool RemoteTech::available() {
  auto _data = this->_connection.invoke("RemoteTech", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<std::string> RemoteTech::ground_stations() {
  auto _data = this->_connection.invoke("RemoteTech", "get_GroundStations", {}, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<RemoteTech::Antenna> RemoteTech::antenna_stream(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return ::krpc::Stream<RemoteTech::Antenna>(this->_connection, this->_connection.build_call("RemoteTech", "Antenna", _args));
}

inline ::krpc::Stream<RemoteTech::Comms> RemoteTech::comms_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<RemoteTech::Comms>(this->_connection, this->_connection.build_call("RemoteTech", "Comms", _args));
}

inline ::krpc::Stream<bool> RemoteTech::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("RemoteTech", "get_Available"));
}

inline ::krpc::Stream<std::vector<std::string>> RemoteTech::ground_stations_stream() {
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("RemoteTech", "get_GroundStations"));
}

inline ::krpc::schema::ProcedureCall RemoteTech::antenna_call(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return this->_connection.build_call("RemoteTech", "Antenna", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::comms_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("RemoteTech", "Comms", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::available_call() {
  return this->_connection.build_call("RemoteTech", "get_Available");
}

inline ::krpc::schema::ProcedureCall RemoteTech::ground_stations_call() {
  return this->_connection.build_call("RemoteTech", "get_GroundStations");
}

inline ::krpc::schema::ProcedureCall RemoteTech::antenna_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna");
}

inline ::krpc::schema::ProcedureCall RemoteTech::comms_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms");
}

inline ::krpc::schema::ProcedureCall RemoteTech::available_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "get_Available");
}

inline ::krpc::schema::ProcedureCall RemoteTech::ground_stations_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "get_GroundStations");
}

inline RemoteTech::Antenna::Antenna():
  RemoteObject("RemoteTech::Antenna") {}

inline RemoteTech::Antenna::Antenna(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "RemoteTech::Antenna", id) {}

inline bool RemoteTech::Antenna::has_connection() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Antenna_get_HasConnection", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Part RemoteTech::Antenna::part() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Antenna_get_Part", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Part _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline RemoteTech::Target RemoteTech::Antenna::target() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Antenna_get_Target", _args, ::krpc::Connection::Returns::value);
  RemoteTech::Target _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RemoteTech::Antenna::set_target(RemoteTech::Target value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RemoteTech", "Antenna_set_Target", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::CelestialBody RemoteTech::Antenna::target_body() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Antenna_get_TargetBody", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::CelestialBody _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RemoteTech::Antenna::set_target_body(SpaceCenter::CelestialBody value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RemoteTech", "Antenna_set_TargetBody", _args, ::krpc::Connection::Returns::value);
}

inline std::string RemoteTech::Antenna::target_ground_station() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Antenna_get_TargetGroundStation", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RemoteTech::Antenna::set_target_ground_station(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RemoteTech", "Antenna_set_TargetGroundStation", _args, ::krpc::Connection::Returns::value);
}

inline SpaceCenter::Vessel RemoteTech::Antenna::target_vessel() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Antenna_get_TargetVessel", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Vessel _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void RemoteTech::Antenna::set_target_vessel(SpaceCenter::Vessel value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("RemoteTech", "Antenna_set_TargetVessel", _args, ::krpc::Connection::Returns::value);
}

inline ::krpc::Stream<bool> RemoteTech::Antenna::has_connection_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("RemoteTech", "Antenna_get_HasConnection", _args));
}

inline ::krpc::Stream<SpaceCenter::Part> RemoteTech::Antenna::part_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Part>(this->_connection, this->_connection.build_call("RemoteTech", "Antenna_get_Part", _args));
}

inline ::krpc::Stream<RemoteTech::Target> RemoteTech::Antenna::target_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<RemoteTech::Target>(this->_connection, this->_connection.build_call("RemoteTech", "Antenna_get_Target", _args));
}

inline ::krpc::Stream<SpaceCenter::CelestialBody> RemoteTech::Antenna::target_body_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::CelestialBody>(this->_connection, this->_connection.build_call("RemoteTech", "Antenna_get_TargetBody", _args));
}

inline ::krpc::Stream<std::string> RemoteTech::Antenna::target_ground_station_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("RemoteTech", "Antenna_get_TargetGroundStation", _args));
}

inline ::krpc::Stream<SpaceCenter::Vessel> RemoteTech::Antenna::target_vessel_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Vessel>(this->_connection, this->_connection.build_call("RemoteTech", "Antenna_get_TargetVessel", _args));
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::has_connection_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Antenna_get_HasConnection", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::part_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Antenna_get_Part", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::target_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Antenna_get_Target", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::set_target_call(RemoteTech::Target value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RemoteTech", "Antenna_set_Target", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::target_body_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Antenna_get_TargetBody", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::set_target_body_call(SpaceCenter::CelestialBody value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RemoteTech", "Antenna_set_TargetBody", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::target_ground_station_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Antenna_get_TargetGroundStation", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::set_target_ground_station_call(std::string value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RemoteTech", "Antenna_set_TargetGroundStation", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::target_vessel_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Antenna_get_TargetVessel", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::set_target_vessel_call(SpaceCenter::Vessel value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("RemoteTech", "Antenna_set_TargetVessel", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::has_connection_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_get_HasConnection");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::part_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_get_Part");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::target_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_get_Target");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::set_target_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_set_Target");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::target_body_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_get_TargetBody");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::set_target_body_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_set_TargetBody");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::target_ground_station_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_get_TargetGroundStation");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::set_target_ground_station_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_set_TargetGroundStation");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::target_vessel_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_get_TargetVessel");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Antenna::set_target_vessel_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Antenna_set_TargetVessel");
}

inline RemoteTech::Comms::Comms():
  RemoteObject("RemoteTech::Comms") {}

inline RemoteTech::Comms::Comms(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "RemoteTech::Comms", id) {}

inline double RemoteTech::Comms::signal_delay_to_vessel(SpaceCenter::Vessel other) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(other));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_SignalDelayToVessel", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<RemoteTech::Antenna> RemoteTech::Comms::antennas() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_get_Antennas", _args, ::krpc::Connection::Returns::value);
  std::vector<RemoteTech::Antenna> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool RemoteTech::Comms::has_connection() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_get_HasConnection", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool RemoteTech::Comms::has_connection_to_ground_station() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_get_HasConnectionToGroundStation", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool RemoteTech::Comms::has_flight_computer() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_get_HasFlightComputer", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool RemoteTech::Comms::has_local_control() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_get_HasLocalControl", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double RemoteTech::Comms::signal_delay() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_get_SignalDelay", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double RemoteTech::Comms::signal_delay_to_ground_station() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_get_SignalDelayToGroundStation", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Vessel RemoteTech::Comms::vessel() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("RemoteTech", "Comms_get_Vessel", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Vessel _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<double> RemoteTech::Comms::signal_delay_to_vessel_stream(SpaceCenter::Vessel other) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(other));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_SignalDelayToVessel", _args));
}

inline ::krpc::Stream<std::vector<RemoteTech::Antenna>> RemoteTech::Comms::antennas_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<RemoteTech::Antenna>>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_get_Antennas", _args));
}

inline ::krpc::Stream<bool> RemoteTech::Comms::has_connection_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_get_HasConnection", _args));
}

inline ::krpc::Stream<bool> RemoteTech::Comms::has_connection_to_ground_station_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_get_HasConnectionToGroundStation", _args));
}

inline ::krpc::Stream<bool> RemoteTech::Comms::has_flight_computer_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_get_HasFlightComputer", _args));
}

inline ::krpc::Stream<bool> RemoteTech::Comms::has_local_control_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_get_HasLocalControl", _args));
}

inline ::krpc::Stream<double> RemoteTech::Comms::signal_delay_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_get_SignalDelay", _args));
}

inline ::krpc::Stream<double> RemoteTech::Comms::signal_delay_to_ground_station_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_get_SignalDelayToGroundStation", _args));
}

inline ::krpc::Stream<SpaceCenter::Vessel> RemoteTech::Comms::vessel_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Vessel>(this->_connection, this->_connection.build_call("RemoteTech", "Comms_get_Vessel", _args));
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::signal_delay_to_vessel_call(SpaceCenter::Vessel other) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(other));
  return this->_connection.build_call("RemoteTech", "Comms_SignalDelayToVessel", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::antennas_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Comms_get_Antennas", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::has_connection_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Comms_get_HasConnection", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::has_connection_to_ground_station_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Comms_get_HasConnectionToGroundStation", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::has_flight_computer_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Comms_get_HasFlightComputer", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::has_local_control_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Comms_get_HasLocalControl", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::signal_delay_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Comms_get_SignalDelay", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::signal_delay_to_ground_station_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Comms_get_SignalDelayToGroundStation", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::vessel_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("RemoteTech", "Comms_get_Vessel", _args);
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::signal_delay_to_vessel_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_SignalDelayToVessel");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::antennas_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_get_Antennas");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::has_connection_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_get_HasConnection");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::has_connection_to_ground_station_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_get_HasConnectionToGroundStation");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::has_flight_computer_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_get_HasFlightComputer");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::has_local_control_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_get_HasLocalControl");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::signal_delay_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_get_SignalDelay");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::signal_delay_to_ground_station_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_get_SignalDelayToGroundStation");
}

inline ::krpc::schema::ProcedureCall RemoteTech::Comms::vessel_call_template() {
  return ::krpc::Connection::build_call("RemoteTech", "Comms_get_Vessel");
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
