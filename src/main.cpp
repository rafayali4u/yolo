#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include "tracker.hpp"
#include <iostream>

int main() {
    // Load YOLO model (ONNX)
    std::string modelPath = "/home/rafay/Desktop/workspace/yoloProject/objectTracking/models/yolov8.onnx";
    cv::dnn::Net net = cv::dnn::readNetFromONNX(modelPath);

    // Open webcam
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Cannot open webcam\n";
        return -1;
    }

    tracker::SORT tracker;

    cv::Mat frame;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        // Preprocess frame for YOLO
        cv::Mat blob = cv::dnn::blobFromImage(frame, 1/255.0, cv::Size(640,640), cv::Scalar(), true, false);
        net.setInput(blob);

        std::vector<cv::Mat> outputs;
        net.forward(outputs, net.getUnconnectedOutLayersNames());

        // Parse detections (YOLOv8 output: [x, y, w, h, conf, class])
        std::vector<cv::Rect> detections;
        float confThreshold = 0.4;

        cv::Mat output = outputs[0]; // assuming single output
        for (int i = 0; i < output.rows; ++i) {
            float conf = output.at<float>(i,4);
            if (conf > confThreshold) {
                int x = static_cast<int>(output.at<float>(i,0) * frame.cols);
                int y = static_cast<int>(output.at<float>(i,1) * frame.rows);
                int w = static_cast<int>(output.at<float>(i,2) * frame.cols);
                int h = static_cast<int>(output.at<float>(i,3) * frame.rows);
                detections.push_back(cv::Rect(x,y,w,h));
            }
        }

        // Update tracker
        std::vector<tracker::TrackedObject> trackedObjects = tracker.update(detections);

        // Draw tracked objects
        for (const auto& obj : trackedObjects) {
            cv::rectangle(frame, obj.bbox, cv::Scalar(0,255,0), 2);
            cv::putText(frame, "ID: " + std::to_string(obj.id),
                        cv::Point(obj.bbox.x, obj.bbox.y-5),
                        cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0,255,0),1);
        }

        cv::imshow("YOLO + Tracking", frame);
        if (cv::waitKey(1) == 27) break; // ESC to exit
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
