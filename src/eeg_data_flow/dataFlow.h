//
#ifndef EEG_PROJ_DATAFLOW_H
#define EEG_PROJ_DATAFLOW_H

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>

#include <glm/vec2.hpp>

class DataFlow {
public:
    DataFlow(unsigned int pointsNum);
    ~DataFlow();
    void update(glm::vec2 point);
    std::vector<double> getYData();
    std::vector<glm::vec2> getData();
    void record();
    void setRecordMode();
    bool getRecordMode();
    unsigned int getDataLength();

private:
    void startRecordThread();

    std::thread rThread;
    std::mutex mutex;
    std::mutex recordThreadMutex;
    std::condition_variable dataChangedCondition;
    std::atomic<bool> dataChanged{false};
    bool recordMode = false;
    std::vector<glm::vec2> data;
};

#endif // EEG_PROJ_DATAFLOW_H
