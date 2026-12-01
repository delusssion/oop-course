#include "geo_coordinate.h"

GeoCoordinate::GeoCoordinate() : latitude_(0.0), longitude_(0.0) {
}

GeoCoordinate::GeoCoordinate(double latitude, double longitude)
    : latitude_(latitude), longitude_(longitude) {
}

double GeoCoordinate::latitude() const {
    return latitude_;
}

double GeoCoordinate::longitude() const {
    return longitude_;
}

bool GeoCoordinate::is_valid() const {
    bool lat_ok = latitude_ >= -90.0 && latitude_ <= 90.0;
    bool lon_ok = longitude_ >= -180.0 && longitude_ <= 180.0;
    return lat_ok && lon_ok;
}

bool GeoCoordinate::operator==(const GeoCoordinate& other) const {
    return latitude_ == other.latitude_ && longitude_ == other.longitude_;
}

bool GeoCoordinate::operator!=(const GeoCoordinate& other) const {
    return !(*this == other);
}

bool GeoCoordinate::operator<(const GeoCoordinate& other) const {
    if (latitude_ != other.latitude_) {
        return latitude_ < other.latitude_;
    }
    return longitude_ < other.longitude_;
}

std::ostream& operator<<(std::ostream& out, const GeoCoordinate& c) {
    out << "(" << c.latitude_ << ", " << c.longitude_ << ")";
    return out;
}
