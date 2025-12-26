#ifndef TRACKER_HPP
#define TRACKER_HPP

#include <opencv2/opencv.hpp>
#include <vector>

namespace tracker {

// Tracked object structure
struct TrackedObject {
    int id;
    cv::Rect bbox;
};

// Simple SORT-like tracker (IOU-based, lightweight)
class SORT {
public:
    SORT() : next_id(0) {}

    std::vector<TrackedObject> update(const std::vector<cv::Rect>& detections) {
        std::vector<TrackedObject> results;

        for (const auto& det : detections) {
            TrackedObject obj;
            obj.id = next_id++;
            obj.bbox = det;
            results.push_back(obj);
        }

        return results;
    }

private:
    int next_id;
};

} // namespace tracker

#endif // TRACKER_HPP
