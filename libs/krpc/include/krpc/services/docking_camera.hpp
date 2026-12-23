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

class DockingCamera : public ::krpc::RemoteService {
 public:
  explicit DockingCamera(const ::krpc::Connection& connection);

  // Class forward declarations
  class Camera;

  /**
   * Get the camera on a part.
   * Throws an exception if the part is not an onboard camera or a docking port.
   * @param part The part.
   */
  DockingCamera::Camera camera(SpaceCenter::Part part);

  /**
   * Whether Docking Camera (KURS) is available.
   */
  bool available();

  ::krpc::Stream<DockingCamera::Camera> camera_stream(SpaceCenter::Part part);

  ::krpc::Stream<bool> available_stream();

  ::krpc::schema::ProcedureCall camera_call(SpaceCenter::Part part);

  ::krpc::schema::ProcedureCall available_call();

  static ::krpc::schema::ProcedureCall camera_call_template();

  static ::krpc::schema::ProcedureCall available_call_template();

  /**
   * A camera from Docking Camera (KURS), on an onboard camera part or a docking port.
   */
  class Camera : public ::krpc::RemoteObject<Camera> {
   public:
    Camera();
    Camera(const ::krpc::Connection& connection, uint64_t id);

    /**
     * The image from the camera, 256 by 256 pixels.
     * Throws an exception if the camera is off or not started.
     * @param format The format of the image.
     * @param quality The quality of a JPEG image, from 1 to 100.
     * @return The image data.
     *
     * The camera is switched on by setting the `IsEnabled` field of its
     * `PartCameraModule` or `DockingCameraModule` to `true`, which also opens
     * the camera window.
     */
    std::string image(StdLib::ImageFormat format, int32_t quality);

    /**
     * Get the part containing this camera.
     */
    SpaceCenter::Part part();

    ::krpc::Stream<std::string> image_stream(StdLib::ImageFormat format, int32_t quality);

    ::krpc::Stream<SpaceCenter::Part> part_stream();

    ::krpc::schema::ProcedureCall image_call(StdLib::ImageFormat format, int32_t quality);

    ::krpc::schema::ProcedureCall part_call();

    static ::krpc::schema::ProcedureCall image_call_template();

    static ::krpc::schema::ProcedureCall part_call_template();
  };
};

}  // namespace services

namespace services {

inline DockingCamera::DockingCamera(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline DockingCamera::Camera DockingCamera::camera(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  auto _data = this->_connection.invoke("DockingCamera", "Camera", _args, ::krpc::Connection::Returns::value);
  DockingCamera::Camera _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool DockingCamera::available() {
  auto _data = this->_connection.invoke("DockingCamera", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<DockingCamera::Camera> DockingCamera::camera_stream(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return ::krpc::Stream<DockingCamera::Camera>(this->_connection, this->_connection.build_call("DockingCamera", "Camera", _args));
}

inline ::krpc::Stream<bool> DockingCamera::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("DockingCamera", "get_Available"));
}

inline ::krpc::schema::ProcedureCall DockingCamera::camera_call(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return this->_connection.build_call("DockingCamera", "Camera", _args);
}

inline ::krpc::schema::ProcedureCall DockingCamera::available_call() {
  return this->_connection.build_call("DockingCamera", "get_Available");
}

inline ::krpc::schema::ProcedureCall DockingCamera::camera_call_template() {
  return ::krpc::Connection::build_call("DockingCamera", "Camera");
}

inline ::krpc::schema::ProcedureCall DockingCamera::available_call_template() {
  return ::krpc::Connection::build_call("DockingCamera", "get_Available");
}

inline DockingCamera::Camera::Camera():
  RemoteObject("DockingCamera::Camera") {}

inline DockingCamera::Camera::Camera(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "DockingCamera::Camera", id) {}

inline std::string DockingCamera::Camera::image(StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  auto _data = this->_connection.invoke("DockingCamera", "Camera_Image", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Part DockingCamera::Camera::part() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("DockingCamera", "Camera_get_Part", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Part _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::string> DockingCamera::Camera::image_stream(StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("DockingCamera", "Camera_Image", _args));
}

inline ::krpc::Stream<SpaceCenter::Part> DockingCamera::Camera::part_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Part>(this->_connection, this->_connection.build_call("DockingCamera", "Camera_get_Part", _args));
}

inline ::krpc::schema::ProcedureCall DockingCamera::Camera::image_call(StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  return this->_connection.build_call("DockingCamera", "Camera_Image", _args);
}

inline ::krpc::schema::ProcedureCall DockingCamera::Camera::part_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("DockingCamera", "Camera_get_Part", _args);
}

inline ::krpc::schema::ProcedureCall DockingCamera::Camera::image_call_template() {
  return ::krpc::Connection::build_call("DockingCamera", "Camera_Image");
}

inline ::krpc::schema::ProcedureCall DockingCamera::Camera::part_call_template() {
  return ::krpc::Connection::build_call("DockingCamera", "Camera_get_Part");
}
}  // namespace services

}  // namespace krpc

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
