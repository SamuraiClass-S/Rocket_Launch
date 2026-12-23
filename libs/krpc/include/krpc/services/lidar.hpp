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

class [[deprecated("Use SpaceCenter::raycast_distance instead.")]] LIDAR : public ::krpc::RemoteService {
 public:
  explicit LIDAR(const ::krpc::Connection& connection);

  // Class forward declarations
  class Laser;

  /**
   * Get the LiDAR on a part.
   *
   * \deprecated Use SpaceCenter::raycast_distance instead.
   */
  [[deprecated("Use SpaceCenter::raycast_distance instead.")]]
  LIDAR::Laser laser(SpaceCenter::Part part);

  /**
   * Whether the LiDAR mod is installed.
   *
   * \deprecated Use SpaceCenter::raycast_distance instead.
   */
  [[deprecated("Use SpaceCenter::raycast_distance instead.")]]
  bool available();

  [[deprecated("Use SpaceCenter::raycast_distance instead.")]] ::krpc::Stream<LIDAR::Laser> laser_stream(SpaceCenter::Part part);

  [[deprecated("Use SpaceCenter::raycast_distance instead.")]] ::krpc::Stream<bool> available_stream();

  [[deprecated("Use SpaceCenter::raycast_distance instead.")]] ::krpc::schema::ProcedureCall laser_call(SpaceCenter::Part part);

  [[deprecated("Use SpaceCenter::raycast_distance instead.")]] ::krpc::schema::ProcedureCall available_call();

  [[deprecated("Use SpaceCenter::raycast_distance instead.")]] static ::krpc::schema::ProcedureCall laser_call_template();

  [[deprecated("Use SpaceCenter::raycast_distance instead.")]] static ::krpc::schema::ProcedureCall available_call_template();

  /**
   * A LiDAR. Obtained by calling krpc::services::LIDAR::laser().
   *
   * \deprecated Use SpaceCenter::raycast_distance instead.
   */
  class [[deprecated("Use SpaceCenter::raycast_distance instead.")]] Laser : public ::krpc::RemoteObject<Laser> {
   public:
    Laser();
    Laser(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Get the point cloud from the LiDAR.
     * Returns an empty list on failure.
     *
     * \deprecated Use SpaceCenter::raycast_distance instead.
     */
    [[deprecated("Use SpaceCenter::raycast_distance instead.")]]
    std::vector<double> cloud();

    /**
     * Get the part containing this LiDAR.
     *
     * \deprecated Use SpaceCenter::raycast_distance instead.
     */
    [[deprecated("Use SpaceCenter::raycast_distance instead.")]]
    SpaceCenter::Part part();

    [[deprecated("Use SpaceCenter::raycast_distance instead.")]] ::krpc::Stream<std::vector<double>> cloud_stream();

    [[deprecated("Use SpaceCenter::raycast_distance instead.")]] ::krpc::Stream<SpaceCenter::Part> part_stream();

    [[deprecated("Use SpaceCenter::raycast_distance instead.")]] ::krpc::schema::ProcedureCall cloud_call();

    [[deprecated("Use SpaceCenter::raycast_distance instead.")]] ::krpc::schema::ProcedureCall part_call();

    [[deprecated("Use SpaceCenter::raycast_distance instead.")]] static ::krpc::schema::ProcedureCall cloud_call_template();

    [[deprecated("Use SpaceCenter::raycast_distance instead.")]] static ::krpc::schema::ProcedureCall part_call_template();
  };
};

}  // namespace services

namespace services {

inline LIDAR::LIDAR(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline LIDAR::Laser LIDAR::laser(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  auto _data = this->_connection.invoke("LIDAR", "Laser", _args, ::krpc::Connection::Returns::value);
  LIDAR::Laser _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool LIDAR::available() {
  auto _data = this->_connection.invoke("LIDAR", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<LIDAR::Laser> LIDAR::laser_stream(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return ::krpc::Stream<LIDAR::Laser>(this->_connection, this->_connection.build_call("LIDAR", "Laser", _args));
}

inline ::krpc::Stream<bool> LIDAR::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("LIDAR", "get_Available"));
}

inline ::krpc::schema::ProcedureCall LIDAR::laser_call(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return this->_connection.build_call("LIDAR", "Laser", _args);
}

inline ::krpc::schema::ProcedureCall LIDAR::available_call() {
  return this->_connection.build_call("LIDAR", "get_Available");
}

inline ::krpc::schema::ProcedureCall LIDAR::laser_call_template() {
  return ::krpc::Connection::build_call("LIDAR", "Laser");
}

inline ::krpc::schema::ProcedureCall LIDAR::available_call_template() {
  return ::krpc::Connection::build_call("LIDAR", "get_Available");
}

inline LIDAR::Laser::Laser():
  RemoteObject("LIDAR::Laser") {}

inline LIDAR::Laser::Laser(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "LIDAR::Laser", id) {}

inline std::vector<double> LIDAR::Laser::cloud() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("LIDAR", "Laser_get_Cloud", _args, ::krpc::Connection::Returns::value);
  std::vector<double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Part LIDAR::Laser::part() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("LIDAR", "Laser_get_Part", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Part _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<double>> LIDAR::Laser::cloud_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<std::vector<double>>(this->_connection, this->_connection.build_call("LIDAR", "Laser_get_Cloud", _args));
}

inline ::krpc::Stream<SpaceCenter::Part> LIDAR::Laser::part_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Part>(this->_connection, this->_connection.build_call("LIDAR", "Laser_get_Part", _args));
}

inline ::krpc::schema::ProcedureCall LIDAR::Laser::cloud_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("LIDAR", "Laser_get_Cloud", _args);
}

inline ::krpc::schema::ProcedureCall LIDAR::Laser::part_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("LIDAR", "Laser_get_Part", _args);
}

inline ::krpc::schema::ProcedureCall LIDAR::Laser::cloud_call_template() {
  return ::krpc::Connection::build_call("LIDAR", "Laser_get_Cloud");
}

inline ::krpc::schema::ProcedureCall LIDAR::Laser::part_call_template() {
  return ::krpc::Connection::build_call("LIDAR", "Laser_get_Part");
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
