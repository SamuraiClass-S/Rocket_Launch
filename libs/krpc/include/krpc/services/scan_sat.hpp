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

class ScanSat : public ::krpc::RemoteService {
 public:
  explicit ScanSat(const ::krpc::Connection& connection);

  // Class forward declarations
  class Scanner;

  // Structure forward declarations
  struct Anomaly;

  /**
   * The projection of a map. See krpc::services::ScanSat::map().
   */
  enum struct MapProjection {
    /**
     * Equirectangular: longitude and latitude map linearly to the horizontal and vertical.
     */
    rectangular = 0,
    /**
     * Kavrayskiy VII, a compromise projection with less distortion at the poles.
     */
    kavrayskiy_vii = 1,
    /**
     * Two polar views side by side, the southern hemisphere on the left.
     */
    polar = 2
  };

  /**
   * The type of a map. See krpc::services::ScanSat::map().
   */
  enum struct MapType {
    /**
     * Terrain height, from the altimetry scans.
     */
    altimetry = 0,
    /**
     * Terrain slope, from the altimetry scans.
     */
    slope = 1,
    /**
     * Biomes, from the biome scan, over the terrain height.
     */
    biome = 2,
    /**
     * The surface as seen from orbit, from the visual scans.
     */
    visual = 3
  };

  /**
   * A set of scan types. Each scan type has its own coverage of a body.
   *
   * The values may be combined.
   */
  enum struct ScanType {
    /**
     * No scan types.
     */
    none = 0,
    /**
     * Low resolution altimetry, the terrain height in steps of 500 meters.
     */
    altimetry_lo_res = 1,
    /**
     * High resolution altimetry, the terrain height and slope.
     */
    altimetry_hi_res = 2,
    /**
     * Low resolution visual imaging.
     */
    visual_lo_res = 4,
    /**
     * Biomes.
     */
    biome = 8,
    /**
     * The positions of anomalies.
     */
    anomaly = 16,
    /**
     * The positions and names of anomalies, from close range.
     */
    anomaly_detail = 32,
    /**
     * High resolution visual imaging.
     */
    visual_hi_res = 64,
    /**
     * Low resolution resource abundance, in steps of 5%.
     */
    resource_lo_res = 128,
    /**
     * High resolution resource abundance.
     */
    resource_hi_res = 256,
    /**
     * Both altimetry scans.
     */
    altimetry = 3,
    /**
     * Both visual scans.
     */
    visual = 68,
    /**
     * Both anomaly scans.
     */
    anomalies = 48,
    /**
     * Both resource scans.
     */
    resources = 384,
    /**
     * Every scan type.
     */
    all = 511
  };

  friend constexpr ScanType operator|(ScanType a, ScanType b) {
    return static_cast<ScanType>(static_cast<int32_t>(a) | static_cast<int32_t>(b));
  }

  friend constexpr ScanType operator&(ScanType a, ScanType b) {
    return static_cast<ScanType>(static_cast<int32_t>(a) & static_cast<int32_t>(b));
  }

  friend constexpr ScanType operator^(ScanType a, ScanType b) {
    return static_cast<ScanType>(static_cast<int32_t>(a) ^ static_cast<int32_t>(b));
  }

  // The complement within the values the enumeration declares
  friend constexpr ScanType operator~(ScanType a) {
    return static_cast<ScanType>(~static_cast<int32_t>(a) & 511);
  }

  friend ScanType& operator|=(ScanType& a, ScanType b) {
    return a = a | b;
  }

  friend ScanType& operator&=(ScanType& a, ScanType b) {
    return a = a & b;
  }

  friend ScanType& operator^=(ScanType& a, ScanType b) {
    return a = a ^ b;
  }

  /**
   * The state of a scanner. See krpc::services::ScanSat::Scanner::state().
   */
  enum struct ScannerState {
    /**
     * Switched off.
     */
    off = 0,
    /**
     * Switched on, and outside its minimum and maximum altitudes.
     */
    out_of_range = 1,
    /**
     * Switched on, and paused as it needs light and the ground below it is in darkness.
     */
    in_darkness = 2,
    /**
     * Scanning between its minimum and best altitudes, with a reduced field of view.
     */
    in_range = 3,
    /**
     * Scanning between its best and maximum altitudes, with its full field of view.
     */
    in_best_range = 4
  };

  /**
   * The anomalies on a body found by either anomaly scan.
   * @param body The body.
   */
  std::vector<ScanSat::Anomaly> anomalies(SpaceCenter::CelestialBody body);

  /**
   * The name of the biome at a position, or `null` if the biome scan does not
   * cover it.
   * Throws an exception if the body has no biomes.
   * @param body The body.
   * @param latitude The latitude, in degrees.
   * @param longitude The longitude, in degrees.
   */
  std::optional<std::string> biome(SpaceCenter::CelestialBody body, double latitude, double longitude);

  /**
   * The fraction of a body covered by scan types, between 0 and 1. For a combination,
   * the mean coverage of its scan types, so 1 only once every one of them is complete.
   * SCANsat reports at most 0.999 until the coverage is complete.
   * Throws an exception if no scan types are given.
   * @param body The body.
   * @param type The scan types.
   */
  double coverage(SpaceCenter::CelestialBody body, ScanSat::ScanType type);

  /**
   * The height of the terrain relative to sea level at a position, in meters, or
   * `null` if no altimetry scan covers it. It is negative over the sea floor. With
   * low resolution altimetry only, the height is rounded toward zero to a multiple of
   * 500 meters.
   * @param body The body.
   * @param latitude The latitude, in degrees.
   * @param longitude The longitude, in degrees.
   */
  std::optional<double> elevation(SpaceCenter::CelestialBody body, double latitude, double longitude);

  /**
   * Whether at least one of the scan types covers a position on a body. For a
   * combination, this is `true` where any one of its scan types covers the position,
   * and not only where all of them do.
   * Throws an exception if no scan types are given.
   * @param body The body.
   * @param latitude The latitude, in degrees.
   * @param longitude The longitude, in degrees.
   * @param type The scan types.
   */
  bool is_covered(SpaceCenter::CelestialBody body, double latitude, double longitude, ScanSat::ScanType type);

  /**
   * A map of a body from the scan data, as an image. The map is half as high as it is
   * wide. Building it takes several game frames.
   * Throws an exception if SCANsat cannot render the map, as when its visual maps are
   * switched off.
   * @param body The body.
   * @param type The type of map.
   * @param width The width of the image in pixels, between 360 and 1440.
   * @param projection The projection.
   * @param color Whether the map is in color, or in grayscale.
   * @param resource The name of a resource to overlay, or an empty string for
   * none. See krpc::services::ScanSat::resources().
   * @param format The format of the image.
   * @param quality The quality of a JPEG image, from 1 to 100.
   */
  std::string map(SpaceCenter::CelestialBody body, ScanSat::MapType type, int32_t width, ScanSat::MapProjection projection, bool color, std::string resource, StdLib::ImageFormat format, int32_t quality);

  /**
   * The abundance of a resource at a position, between 0 and 1, or `null` if no
   * resource scan covers it. With the low resolution scan only, the abundance is rounded
   * down to a multiple of 0.05.
   * Throws an exception if SCANsat's resource scanning is off, or SCANsat does not map
   * the resource.
   * @param body The body.
   * @param latitude The latitude, in degrees.
   * @param longitude The longitude, in degrees.
   * @param resource The name of the resource. See krpc::services::ScanSat::resources().
   */
  std::optional<double> resource_abundance(SpaceCenter::CelestialBody body, double latitude, double longitude, std::string resource);

  /**
   * The scanner on a part.
   * Throws an exception if the part has no SCANsat scanner.
   * @param part The part.
   */
  ScanSat::Scanner scanner(SpaceCenter::Part part);

  /**
   * The SCANsat scanners on a vessel.
   * @param vessel The vessel.
   */
  std::vector<ScanSat::Scanner> scanners(SpaceCenter::Vessel vessel);

  /**
   * The terrain slope at a position, in degrees, or `null` if high resolution
   * altimetry does not cover it. The slope is averaged over points 5 meters apart.
   * @param body The body.
   * @param latitude The latitude, in degrees.
   * @param longitude The longitude, in degrees.
   */
  std::optional<double> slope(SpaceCenter::CelestialBody body, double latitude, double longitude);

  /**
   * Whether SCANsat is available.
   */
  bool available();

  /**
   * Whether scanners scan while their vessel is not the active vessel. A setting of
   * SCANsat.
   */
  bool background_scanning();

  /**
   * Whether resource abundances are approximate until a surface sample is taken in the
   * biome. A setting of SCANsat.
   */
  bool biome_lock();

  /**
   * Whether scanners that need light stop scanning in darkness. A setting of SCANsat.
   */
  bool daylight_check();

  /**
   * Whether the stock orbital survey fills the high resolution resource scan of a body
   * at once. A setting of SCANsat.
   */
  bool instant_resource_scan();

  /**
   * Whether a narrow-band scanner is needed on the vessel for exact resource
   * abundances. A setting of SCANsat.
   */
  bool require_narrow_band();

  /**
   * The names of the resources SCANsat maps. Empty if SCANsat's resource scanning
   * is off.
   */
  std::vector<std::string> resources();

  /**
   * Whether the stock resource scanners work. A setting of SCANsat.
   */
  bool stock_resource_scan();

  ::krpc::Stream<std::vector<ScanSat::Anomaly>> anomalies_stream(SpaceCenter::CelestialBody body);

  ::krpc::Stream<std::optional<std::string>> biome_stream(SpaceCenter::CelestialBody body, double latitude, double longitude);

  ::krpc::Stream<double> coverage_stream(SpaceCenter::CelestialBody body, ScanSat::ScanType type);

  ::krpc::Stream<std::optional<double>> elevation_stream(SpaceCenter::CelestialBody body, double latitude, double longitude);

  ::krpc::Stream<bool> is_covered_stream(SpaceCenter::CelestialBody body, double latitude, double longitude, ScanSat::ScanType type);

  ::krpc::Stream<std::string> map_stream(SpaceCenter::CelestialBody body, ScanSat::MapType type, int32_t width, ScanSat::MapProjection projection, bool color, std::string resource, StdLib::ImageFormat format, int32_t quality);

  ::krpc::Stream<std::optional<double>> resource_abundance_stream(SpaceCenter::CelestialBody body, double latitude, double longitude, std::string resource);

  ::krpc::Stream<ScanSat::Scanner> scanner_stream(SpaceCenter::Part part);

  ::krpc::Stream<std::vector<ScanSat::Scanner>> scanners_stream(SpaceCenter::Vessel vessel);

  ::krpc::Stream<std::optional<double>> slope_stream(SpaceCenter::CelestialBody body, double latitude, double longitude);

  ::krpc::Stream<bool> available_stream();

  ::krpc::Stream<bool> background_scanning_stream();

  ::krpc::Stream<bool> biome_lock_stream();

  ::krpc::Stream<bool> daylight_check_stream();

  ::krpc::Stream<bool> instant_resource_scan_stream();

  ::krpc::Stream<bool> require_narrow_band_stream();

  ::krpc::Stream<std::vector<std::string>> resources_stream();

  ::krpc::Stream<bool> stock_resource_scan_stream();

  ::krpc::schema::ProcedureCall anomalies_call(SpaceCenter::CelestialBody body);

  ::krpc::schema::ProcedureCall biome_call(SpaceCenter::CelestialBody body, double latitude, double longitude);

  ::krpc::schema::ProcedureCall coverage_call(SpaceCenter::CelestialBody body, ScanSat::ScanType type);

  ::krpc::schema::ProcedureCall elevation_call(SpaceCenter::CelestialBody body, double latitude, double longitude);

  ::krpc::schema::ProcedureCall is_covered_call(SpaceCenter::CelestialBody body, double latitude, double longitude, ScanSat::ScanType type);

  ::krpc::schema::ProcedureCall map_call(SpaceCenter::CelestialBody body, ScanSat::MapType type, int32_t width, ScanSat::MapProjection projection, bool color, std::string resource, StdLib::ImageFormat format, int32_t quality);

  ::krpc::schema::ProcedureCall resource_abundance_call(SpaceCenter::CelestialBody body, double latitude, double longitude, std::string resource);

  ::krpc::schema::ProcedureCall scanner_call(SpaceCenter::Part part);

  ::krpc::schema::ProcedureCall scanners_call(SpaceCenter::Vessel vessel);

  ::krpc::schema::ProcedureCall slope_call(SpaceCenter::CelestialBody body, double latitude, double longitude);

  ::krpc::schema::ProcedureCall available_call();

  ::krpc::schema::ProcedureCall background_scanning_call();

  ::krpc::schema::ProcedureCall biome_lock_call();

  ::krpc::schema::ProcedureCall daylight_check_call();

  ::krpc::schema::ProcedureCall instant_resource_scan_call();

  ::krpc::schema::ProcedureCall require_narrow_band_call();

  ::krpc::schema::ProcedureCall resources_call();

  ::krpc::schema::ProcedureCall stock_resource_scan_call();

  static ::krpc::schema::ProcedureCall anomalies_call_template();

  static ::krpc::schema::ProcedureCall biome_call_template();

  static ::krpc::schema::ProcedureCall coverage_call_template();

  static ::krpc::schema::ProcedureCall elevation_call_template();

  static ::krpc::schema::ProcedureCall is_covered_call_template();

  static ::krpc::schema::ProcedureCall map_call_template();

  static ::krpc::schema::ProcedureCall resource_abundance_call_template();

  static ::krpc::schema::ProcedureCall scanner_call_template();

  static ::krpc::schema::ProcedureCall scanners_call_template();

  static ::krpc::schema::ProcedureCall slope_call_template();

  static ::krpc::schema::ProcedureCall available_call_template();

  static ::krpc::schema::ProcedureCall background_scanning_call_template();

  static ::krpc::schema::ProcedureCall biome_lock_call_template();

  static ::krpc::schema::ProcedureCall daylight_check_call_template();

  static ::krpc::schema::ProcedureCall instant_resource_scan_call_template();

  static ::krpc::schema::ProcedureCall require_narrow_band_call_template();

  static ::krpc::schema::ProcedureCall resources_call_template();

  static ::krpc::schema::ProcedureCall stock_resource_scan_call_template();

  /**
   * A SCANsat scanner on a part. Obtained by calling krpc::services::ScanSat::scanner() or
   * krpc::services::ScanSat::scanners().
   */
  class Scanner : public ::krpc::RemoteObject<Scanner> {
   public:
    Scanner();
    Scanner(const ::krpc::Connection& connection, uint64_t id);

    /**
     * Returns whether the scanner is switched on, and switches it on or off, as the buttons
     * of the part do.
     *
     * A resource scanner only switches on when krpc::services::ScanSat::instant_resource_scan()
     * is off, or krpc::services::ScanSat::stock_resource_scan() is off.
     */
    bool active();

    /**
     * Returns whether the scanner is switched on, and switches it on or off, as the buttons
     * of the part do.
     *
     * A resource scanner only switches on when krpc::services::ScanSat::instant_resource_scan()
     * is off, or krpc::services::ScanSat::stock_resource_scan() is off.
     */
    void set_active(bool value);

    /**
     * The lowest altitude for the full field of view, in meters.
     */
    float best_altitude();

    /**
     * The field of view of the scanner at its best altitude, in degrees.
     */
    float field_of_view();

    /**
     * The highest altitude the scanner scans at, in meters.
     */
    float max_altitude();

    /**
     * The lowest altitude the scanner scans at, in meters.
     */
    float min_altitude();

    /**
     * The part containing this scanner.
     */
    SpaceCenter::Part part();

    /**
     * Whether the scanner only scans in daylight, when krpc::services::ScanSat::daylight_check()
     * is on.
     */
    bool requires_light();

    /**
     * The scan types of the scanner.
     */
    ScanSat::ScanType scan_types();

    /**
     * The state of the scanner.
     */
    ScanSat::ScannerState state();

    ::krpc::Stream<bool> active_stream();

    ::krpc::Stream<float> best_altitude_stream();

    ::krpc::Stream<float> field_of_view_stream();

    ::krpc::Stream<float> max_altitude_stream();

    ::krpc::Stream<float> min_altitude_stream();

    ::krpc::Stream<SpaceCenter::Part> part_stream();

    ::krpc::Stream<bool> requires_light_stream();

    ::krpc::Stream<ScanSat::ScanType> scan_types_stream();

    ::krpc::Stream<ScanSat::ScannerState> state_stream();

    ::krpc::schema::ProcedureCall active_call();

    ::krpc::schema::ProcedureCall set_active_call(bool value);

    ::krpc::schema::ProcedureCall best_altitude_call();

    ::krpc::schema::ProcedureCall field_of_view_call();

    ::krpc::schema::ProcedureCall max_altitude_call();

    ::krpc::schema::ProcedureCall min_altitude_call();

    ::krpc::schema::ProcedureCall part_call();

    ::krpc::schema::ProcedureCall requires_light_call();

    ::krpc::schema::ProcedureCall scan_types_call();

    ::krpc::schema::ProcedureCall state_call();

    static ::krpc::schema::ProcedureCall active_call_template();

    static ::krpc::schema::ProcedureCall set_active_call_template();

    static ::krpc::schema::ProcedureCall best_altitude_call_template();

    static ::krpc::schema::ProcedureCall field_of_view_call_template();

    static ::krpc::schema::ProcedureCall max_altitude_call_template();

    static ::krpc::schema::ProcedureCall min_altitude_call_template();

    static ::krpc::schema::ProcedureCall part_call_template();

    static ::krpc::schema::ProcedureCall requires_light_call_template();

    static ::krpc::schema::ProcedureCall scan_types_call_template();

    static ::krpc::schema::ProcedureCall state_call_template();
  };

  /**
   * An anomaly found by either anomaly scan. See krpc::services::ScanSat::anomalies().
   */
  struct Anomaly {
    /**
     * The name of the anomaly, or `null` until the anomaly detail scan covers it.
     */
    std::optional<std::string> name;
    /**
     * The latitude of the anomaly, in degrees.
     */
    double latitude;
    /**
     * The longitude of the anomaly, in degrees.
     */
    double longitude;

    Anomaly() : name(), latitude(), longitude() {}

    Anomaly(std::optional<std::string> name, double latitude, double longitude) :
name(name), latitude(latitude), longitude(longitude) {}

    bool operator==(const Anomaly& other) const {
      return this->name == other.name && this->latitude == other.latitude && this->longitude == other.longitude;
    }

    bool operator!=(const Anomaly& other) const {
      return !(*this == other);
    }

    // Ordered by the fields in turn, which is how a tuple of the same values orders
    bool operator<(const Anomaly& other) const {
      if (name < other.name)
        return true;
      if (other.name < name)
        return false;
      if (latitude < other.latitude)
        return true;
      if (other.latitude < latitude)
        return false;
      if (longitude < other.longitude)
        return true;
      return false;
    }

    bool operator>(const Anomaly& other) const {
      return other < *this;
    }

    bool operator<=(const Anomaly& other) const {
      return !(other < *this);
    }

    bool operator>=(const Anomaly& other) const {
      return !(*this < other);
    }
  };
};

}  // namespace services

namespace encoder {

  inline std::string encode(const services::ScanSat::MapProjection& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::ScanSat::MapType& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::ScanSat::ScanType& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  inline std::string encode(const services::ScanSat::ScannerState& value) {
    return krpc::encoder::encode(static_cast<int32_t>(value));
  }

  // A structure is sent as the values of its fields in order, which is the same encoding as
  // a tuple of those values. See the note on the collection encoders for why the message it
  // is sent in is kept between calls.
  inline std::string encode(const services::ScanSat::Anomaly& value) {
    static thread_local krpc::schema::Tuple structMessage;
    structMessage.Clear();
    structMessage.add_items(encode_item(value.name));
    structMessage.add_items(encode_item(value.latitude));
    structMessage.add_items(encode_item(value.longitude));
    return krpc::encoder::encode(structMessage);
  }

}  // namespace encoder

namespace decoder {

  inline void decode(services::ScanSat::MapProjection& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::ScanSat::MapProjection>(x);
  }

  inline void decode(services::ScanSat::MapType& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::ScanSat::MapType>(x);
  }

  inline void decode(services::ScanSat::ScanType& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::ScanSat::ScanType>(x);
  }

  inline void decode(services::ScanSat::ScannerState& value, const std::string& data, ::krpc::Connection* connection) {
    int32_t x;
    decode(x, data, connection);
    value = static_cast<services::ScanSat::ScannerState>(x);
  }

  // Fields are only ever appended to a structure, so a value from a newer server may carry
  // more items than this client knows about, and those are ignored.
  inline void decode(services::ScanSat::Anomaly& value, const std::string& data, ::krpc::Connection* connection) {
    static thread_local krpc::schema::Tuple structMessage;
    if (!structMessage.ParseFromString(data)) throw EncodingError("Failed to decode message");
    if (structMessage.items_size() < 3)
      throw EncodingError("Value for Anomaly does not have all of its fields");
    decode_item(value.name, structMessage.items(0), connection);
    decode_item(value.latitude, structMessage.items(1), connection);
    decode_item(value.longitude, structMessage.items(2), connection);
  }

}  // namespace decoder

inline std::size_t hash_value(const services::ScanSat::Anomaly& value) {
  std::size_t seed = 0;
  hash_combine(&seed, hash_value(value.name));
  hash_combine(&seed, hash_value(value.latitude));
  hash_combine(&seed, hash_value(value.longitude));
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

inline ScanSat::ScanSat(const ::krpc::Connection& connection):
  RemoteService(connection) {
}

inline std::vector<ScanSat::Anomaly> ScanSat::anomalies(SpaceCenter::CelestialBody body) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(body));
  auto _data = this->_connection.invoke("ScanSat", "Anomalies", _args, ::krpc::Connection::Returns::value);
  std::vector<ScanSat::Anomaly> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<std::string> ScanSat::biome(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  auto _data = this->_connection.invoke("ScanSat", "Biome", _args, ::krpc::Connection::Returns::value);
  std::optional<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline double ScanSat::coverage(SpaceCenter::CelestialBody body, ScanSat::ScanType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(type));
  auto _data = this->_connection.invoke("ScanSat", "Coverage", _args, ::krpc::Connection::Returns::value);
  double _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<double> ScanSat::elevation(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  auto _data = this->_connection.invoke("ScanSat", "Elevation", _args, ::krpc::Connection::Returns::value);
  std::optional<double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::is_covered(SpaceCenter::CelestialBody body, double latitude, double longitude, ScanSat::ScanType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(type));
  auto _data = this->_connection.invoke("ScanSat", "IsCovered", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::string ScanSat::map(SpaceCenter::CelestialBody body, ScanSat::MapType type, int32_t width = 720, ScanSat::MapProjection projection = ScanSat::MapProjection::rectangular, bool color = true, std::string resource = "", StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(8);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(type));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(projection));
  _args.push_back(encoder::encode_arg(color));
  _args.push_back(encoder::encode_arg(resource));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  auto _data = this->_connection.invoke("ScanSat", "Map", _args, ::krpc::Connection::Returns::value);
  std::string _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<double> ScanSat::resource_abundance(SpaceCenter::CelestialBody body, double latitude, double longitude, std::string resource) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(resource));
  auto _data = this->_connection.invoke("ScanSat", "ResourceAbundance", _args, ::krpc::Connection::Returns::value);
  std::optional<double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ScanSat::Scanner ScanSat::scanner(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  auto _data = this->_connection.invoke("ScanSat", "Scanner", _args, ::krpc::Connection::Returns::value);
  ScanSat::Scanner _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<ScanSat::Scanner> ScanSat::scanners(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  auto _data = this->_connection.invoke("ScanSat", "Scanners", _args, ::krpc::Connection::Returns::value);
  std::vector<ScanSat::Scanner> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::optional<double> ScanSat::slope(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  auto _data = this->_connection.invoke("ScanSat", "Slope", _args, ::krpc::Connection::Returns::value);
  std::optional<double> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::available() {
  auto _data = this->_connection.invoke("ScanSat", "get_Available", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::background_scanning() {
  auto _data = this->_connection.invoke("ScanSat", "get_BackgroundScanning", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::biome_lock() {
  auto _data = this->_connection.invoke("ScanSat", "get_BiomeLock", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::daylight_check() {
  auto _data = this->_connection.invoke("ScanSat", "get_DaylightCheck", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::instant_resource_scan() {
  auto _data = this->_connection.invoke("ScanSat", "get_InstantResourceScan", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::require_narrow_band() {
  auto _data = this->_connection.invoke("ScanSat", "get_RequireNarrowBand", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline std::vector<std::string> ScanSat::resources() {
  auto _data = this->_connection.invoke("ScanSat", "get_Resources", {}, ::krpc::Connection::Returns::value);
  std::vector<std::string> _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::stock_resource_scan() {
  auto _data = this->_connection.invoke("ScanSat", "get_StockResourceScan", {}, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<std::vector<ScanSat::Anomaly>> ScanSat::anomalies_stream(SpaceCenter::CelestialBody body) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(body));
  return ::krpc::Stream<std::vector<ScanSat::Anomaly>>(this->_connection, this->_connection.build_call("ScanSat", "Anomalies", _args));
}

inline ::krpc::Stream<std::optional<std::string>> ScanSat::biome_stream(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return ::krpc::Stream<std::optional<std::string>>(this->_connection, this->_connection.build_call("ScanSat", "Biome", _args));
}

inline ::krpc::Stream<double> ScanSat::coverage_stream(SpaceCenter::CelestialBody body, ScanSat::ScanType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(type));
  return ::krpc::Stream<double>(this->_connection, this->_connection.build_call("ScanSat", "Coverage", _args));
}

inline ::krpc::Stream<std::optional<double>> ScanSat::elevation_stream(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return ::krpc::Stream<std::optional<double>>(this->_connection, this->_connection.build_call("ScanSat", "Elevation", _args));
}

inline ::krpc::Stream<bool> ScanSat::is_covered_stream(SpaceCenter::CelestialBody body, double latitude, double longitude, ScanSat::ScanType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(type));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "IsCovered", _args));
}

inline ::krpc::Stream<std::string> ScanSat::map_stream(SpaceCenter::CelestialBody body, ScanSat::MapType type, int32_t width = 720, ScanSat::MapProjection projection = ScanSat::MapProjection::rectangular, bool color = true, std::string resource = "", StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(8);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(type));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(projection));
  _args.push_back(encoder::encode_arg(color));
  _args.push_back(encoder::encode_arg(resource));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  return ::krpc::Stream<std::string>(this->_connection, this->_connection.build_call("ScanSat", "Map", _args));
}

inline ::krpc::Stream<std::optional<double>> ScanSat::resource_abundance_stream(SpaceCenter::CelestialBody body, double latitude, double longitude, std::string resource) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(resource));
  return ::krpc::Stream<std::optional<double>>(this->_connection, this->_connection.build_call("ScanSat", "ResourceAbundance", _args));
}

inline ::krpc::Stream<ScanSat::Scanner> ScanSat::scanner_stream(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return ::krpc::Stream<ScanSat::Scanner>(this->_connection, this->_connection.build_call("ScanSat", "Scanner", _args));
}

inline ::krpc::Stream<std::vector<ScanSat::Scanner>> ScanSat::scanners_stream(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return ::krpc::Stream<std::vector<ScanSat::Scanner>>(this->_connection, this->_connection.build_call("ScanSat", "Scanners", _args));
}

inline ::krpc::Stream<std::optional<double>> ScanSat::slope_stream(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return ::krpc::Stream<std::optional<double>>(this->_connection, this->_connection.build_call("ScanSat", "Slope", _args));
}

inline ::krpc::Stream<bool> ScanSat::available_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "get_Available"));
}

inline ::krpc::Stream<bool> ScanSat::background_scanning_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "get_BackgroundScanning"));
}

inline ::krpc::Stream<bool> ScanSat::biome_lock_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "get_BiomeLock"));
}

inline ::krpc::Stream<bool> ScanSat::daylight_check_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "get_DaylightCheck"));
}

inline ::krpc::Stream<bool> ScanSat::instant_resource_scan_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "get_InstantResourceScan"));
}

inline ::krpc::Stream<bool> ScanSat::require_narrow_band_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "get_RequireNarrowBand"));
}

inline ::krpc::Stream<std::vector<std::string>> ScanSat::resources_stream() {
  return ::krpc::Stream<std::vector<std::string>>(this->_connection, this->_connection.build_call("ScanSat", "get_Resources"));
}

inline ::krpc::Stream<bool> ScanSat::stock_resource_scan_stream() {
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "get_StockResourceScan"));
}

inline ::krpc::schema::ProcedureCall ScanSat::anomalies_call(SpaceCenter::CelestialBody body) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(body));
  return this->_connection.build_call("ScanSat", "Anomalies", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::biome_call(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return this->_connection.build_call("ScanSat", "Biome", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::coverage_call(SpaceCenter::CelestialBody body, ScanSat::ScanType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(type));
  return this->_connection.build_call("ScanSat", "Coverage", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::elevation_call(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return this->_connection.build_call("ScanSat", "Elevation", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::is_covered_call(SpaceCenter::CelestialBody body, double latitude, double longitude, ScanSat::ScanType type) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(type));
  return this->_connection.build_call("ScanSat", "IsCovered", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::map_call(SpaceCenter::CelestialBody body, ScanSat::MapType type, int32_t width = 720, ScanSat::MapProjection projection = ScanSat::MapProjection::rectangular, bool color = true, std::string resource = "", StdLib::ImageFormat format = StdLib::ImageFormat::png, int32_t quality = 75) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(8);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(type));
  _args.push_back(encoder::encode_arg(width));
  _args.push_back(encoder::encode_arg(projection));
  _args.push_back(encoder::encode_arg(color));
  _args.push_back(encoder::encode_arg(resource));
  _args.push_back(encoder::encode_arg(format));
  _args.push_back(encoder::encode_arg(quality));
  return this->_connection.build_call("ScanSat", "Map", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::resource_abundance_call(SpaceCenter::CelestialBody body, double latitude, double longitude, std::string resource) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(4);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  _args.push_back(encoder::encode_arg(resource));
  return this->_connection.build_call("ScanSat", "ResourceAbundance", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::scanner_call(SpaceCenter::Part part) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(part));
  return this->_connection.build_call("ScanSat", "Scanner", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::scanners_call(SpaceCenter::Vessel vessel) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(vessel));
  return this->_connection.build_call("ScanSat", "Scanners", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::slope_call(SpaceCenter::CelestialBody body, double latitude, double longitude) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(3);
  _args.push_back(encoder::encode_arg(body));
  _args.push_back(encoder::encode_arg(latitude));
  _args.push_back(encoder::encode_arg(longitude));
  return this->_connection.build_call("ScanSat", "Slope", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::available_call() {
  return this->_connection.build_call("ScanSat", "get_Available");
}

inline ::krpc::schema::ProcedureCall ScanSat::background_scanning_call() {
  return this->_connection.build_call("ScanSat", "get_BackgroundScanning");
}

inline ::krpc::schema::ProcedureCall ScanSat::biome_lock_call() {
  return this->_connection.build_call("ScanSat", "get_BiomeLock");
}

inline ::krpc::schema::ProcedureCall ScanSat::daylight_check_call() {
  return this->_connection.build_call("ScanSat", "get_DaylightCheck");
}

inline ::krpc::schema::ProcedureCall ScanSat::instant_resource_scan_call() {
  return this->_connection.build_call("ScanSat", "get_InstantResourceScan");
}

inline ::krpc::schema::ProcedureCall ScanSat::require_narrow_band_call() {
  return this->_connection.build_call("ScanSat", "get_RequireNarrowBand");
}

inline ::krpc::schema::ProcedureCall ScanSat::resources_call() {
  return this->_connection.build_call("ScanSat", "get_Resources");
}

inline ::krpc::schema::ProcedureCall ScanSat::stock_resource_scan_call() {
  return this->_connection.build_call("ScanSat", "get_StockResourceScan");
}

inline ::krpc::schema::ProcedureCall ScanSat::anomalies_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Anomalies");
}

inline ::krpc::schema::ProcedureCall ScanSat::biome_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Biome");
}

inline ::krpc::schema::ProcedureCall ScanSat::coverage_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Coverage");
}

inline ::krpc::schema::ProcedureCall ScanSat::elevation_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Elevation");
}

inline ::krpc::schema::ProcedureCall ScanSat::is_covered_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "IsCovered");
}

inline ::krpc::schema::ProcedureCall ScanSat::map_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Map");
}

inline ::krpc::schema::ProcedureCall ScanSat::resource_abundance_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "ResourceAbundance");
}

inline ::krpc::schema::ProcedureCall ScanSat::scanner_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner");
}

inline ::krpc::schema::ProcedureCall ScanSat::scanners_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanners");
}

inline ::krpc::schema::ProcedureCall ScanSat::slope_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Slope");
}

inline ::krpc::schema::ProcedureCall ScanSat::available_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "get_Available");
}

inline ::krpc::schema::ProcedureCall ScanSat::background_scanning_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "get_BackgroundScanning");
}

inline ::krpc::schema::ProcedureCall ScanSat::biome_lock_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "get_BiomeLock");
}

inline ::krpc::schema::ProcedureCall ScanSat::daylight_check_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "get_DaylightCheck");
}

inline ::krpc::schema::ProcedureCall ScanSat::instant_resource_scan_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "get_InstantResourceScan");
}

inline ::krpc::schema::ProcedureCall ScanSat::require_narrow_band_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "get_RequireNarrowBand");
}

inline ::krpc::schema::ProcedureCall ScanSat::resources_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "get_Resources");
}

inline ::krpc::schema::ProcedureCall ScanSat::stock_resource_scan_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "get_StockResourceScan");
}

inline ScanSat::Scanner::Scanner():
  RemoteObject("ScanSat::Scanner") {}

inline ScanSat::Scanner::Scanner(const ::krpc::Connection& connection, uint64_t id):
  RemoteObject(connection, "ScanSat::Scanner", id) {}

inline bool ScanSat::Scanner::active() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_Active", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline void ScanSat::Scanner::set_active(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  this->_connection.invoke("ScanSat", "Scanner_set_Active", _args, ::krpc::Connection::Returns::value);
}

inline float ScanSat::Scanner::best_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_BestAltitude", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float ScanSat::Scanner::field_of_view() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_FieldOfView", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float ScanSat::Scanner::max_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_MaxAltitude", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline float ScanSat::Scanner::min_altitude() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_MinAltitude", _args, ::krpc::Connection::Returns::value);
  float _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline SpaceCenter::Part ScanSat::Scanner::part() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_Part", _args, ::krpc::Connection::Returns::value);
  SpaceCenter::Part _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline bool ScanSat::Scanner::requires_light() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_RequiresLight", _args, ::krpc::Connection::Returns::value);
  bool _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ScanSat::ScanType ScanSat::Scanner::scan_types() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_ScanTypes", _args, ::krpc::Connection::Returns::value);
  ScanSat::ScanType _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ScanSat::ScannerState ScanSat::Scanner::state() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  auto _data = this->_connection.invoke("ScanSat", "Scanner_get_State", _args, ::krpc::Connection::Returns::value);
  ScanSat::ScannerState _result{};
  decoder::decode_result(_result, _data, &this->_connection);
  return _result;
}

inline ::krpc::Stream<bool> ScanSat::Scanner::active_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_Active", _args));
}

inline ::krpc::Stream<float> ScanSat::Scanner::best_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_BestAltitude", _args));
}

inline ::krpc::Stream<float> ScanSat::Scanner::field_of_view_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_FieldOfView", _args));
}

inline ::krpc::Stream<float> ScanSat::Scanner::max_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_MaxAltitude", _args));
}

inline ::krpc::Stream<float> ScanSat::Scanner::min_altitude_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<float>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_MinAltitude", _args));
}

inline ::krpc::Stream<SpaceCenter::Part> ScanSat::Scanner::part_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<SpaceCenter::Part>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_Part", _args));
}

inline ::krpc::Stream<bool> ScanSat::Scanner::requires_light_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<bool>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_RequiresLight", _args));
}

inline ::krpc::Stream<ScanSat::ScanType> ScanSat::Scanner::scan_types_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<ScanSat::ScanType>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_ScanTypes", _args));
}

inline ::krpc::Stream<ScanSat::ScannerState> ScanSat::Scanner::state_stream() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return ::krpc::Stream<ScanSat::ScannerState>(this->_connection, this->_connection.build_call("ScanSat", "Scanner_get_State", _args));
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::active_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_Active", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::set_active_call(bool value) {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(2);
  _args.push_back(encoder::encode_arg(*this));
  _args.push_back(encoder::encode_arg(value));
  return this->_connection.build_call("ScanSat", "Scanner_set_Active", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::best_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_BestAltitude", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::field_of_view_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_FieldOfView", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::max_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_MaxAltitude", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::min_altitude_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_MinAltitude", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::part_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_Part", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::requires_light_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_RequiresLight", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::scan_types_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_ScanTypes", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::state_call() {
  std::vector<krpc::encoder::Value> _args;
  _args.reserve(1);
  _args.push_back(encoder::encode_arg(*this));
  return this->_connection.build_call("ScanSat", "Scanner_get_State", _args);
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::active_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_Active");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::set_active_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_set_Active");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::best_altitude_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_BestAltitude");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::field_of_view_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_FieldOfView");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::max_altitude_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_MaxAltitude");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::min_altitude_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_MinAltitude");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::part_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_Part");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::requires_light_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_RequiresLight");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::scan_types_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_ScanTypes");
}

inline ::krpc::schema::ProcedureCall ScanSat::Scanner::state_call_template() {
  return ::krpc::Connection::build_call("ScanSat", "Scanner_get_State");
}
}  // namespace services

}  // namespace krpc

// A structure is a type of this program's own, so unlike a tuple it can be given a std::hash,
// and an unordered container of one needs nothing further.
namespace std {

template <>
struct hash<krpc::services::ScanSat::Anomaly> {
  std::size_t operator()(const krpc::services::ScanSat::Anomaly& value) const {
    return krpc::hash_value(value);
  }
};

}  // namespace std

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif
