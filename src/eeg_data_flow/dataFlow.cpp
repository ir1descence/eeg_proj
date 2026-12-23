#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <ctime>

#include "dataFlow.h"

//
// Created by iridescent on 28.04.22.
//
void DataFlow::update(glm::vec2 d) {
    {
        std::lock_guard<std::mutex> guard(mutex);
        data.push_back(d);
        if (data.size() > 0) {
            data.erase(data.begin());
        }
        dataChanged.store(true, std::memory_order_release);
    }
    dataChangedCondition.notify_one();
}

void DataFlow::setRecordMode() {
    std::lock_guard<std::mutex> threadGuard(recordThreadMutex);

    bool shouldStart;
    {
        std::lock_guard<std::mutex> dataGuard(mutex);
        shouldStart = !recordMode;
        if (!shouldStart) {
            recordMode = false;
        }
    }

    if (!shouldStart) {
        dataChangedCondition.notify_all();
        if (rThread.joinable()) {
            rThread.join();
        }
        return;
    }

    // A stopped worker remains joinable until it is joined, and assigning a new
    // std::thread in that state would terminate the process.
    if (rThread.joinable()) {
        dataChangedCondition.notify_all();
        rThread.join();
    }

    {
        std::lock_guard<std::mutex> dataGuard(mutex);
        recordMode = true;
    }
    startRecordThread();
}

void DataFlow::record() {
    std::lock_guard<std::mutex> threadGuard(recordThreadMutex);

    {
        std::lock_guard<std::mutex> dataGuard(mutex);
        if (recordMode && rThread.joinable()) {
            return;
        }
    }

    if (rThread.joinable()) {
        dataChangedCondition.notify_all();
        rThread.join();
    }

    {
        std::lock_guard<std::mutex> dataGuard(mutex);
        recordMode = true;
    }
    startRecordThread();
}

void DataFlow::startRecordThread() {
    rThread = std::thread([this] {
        std::ofstream file;
        std::time_t result = std::time(nullptr);
        std::stringstream sstream;
        sstream << std::put_time(std::localtime(&result), "%F_%T");
        file.open(sstream.str() + ".txt", std::ios::out);
        if (!file.is_open()) {
            std::cerr << "Could not open recording file: " << sstream.str() << ".txt\n";
            std::lock_guard<std::mutex> dataGuard(mutex);
            recordMode = false;
            return;
        }

        while (true) {
            double latestValue;
            {
                std::unique_lock<std::mutex> dataGuard(mutex);
                dataChangedCondition.wait(dataGuard, [this] {
                    return !recordMode || dataChanged.load(std::memory_order_acquire);
                });
                if (!recordMode) {
                    break;
                }

                if (data.empty()) {
                    dataChanged.store(false, std::memory_order_release);
                    continue;
                }

                latestValue = data.back()[1];
                dataChanged.store(false, std::memory_order_release);
            }

            file << latestValue << " ";
        }

        file.close();
    });
}

DataFlow::DataFlow(unsigned int pointsNum) : data(pointsNum, {0,0}) {
}

DataFlow::~DataFlow() {
    {
        std::lock_guard<std::mutex> threadGuard(recordThreadMutex);
        {
            std::lock_guard<std::mutex> dataGuard(mutex);
            recordMode = false;
        }
        dataChangedCondition.notify_all();
        if (rThread.joinable()) {
            rThread.join();
        }
    }
}


std::vector<glm::vec2> DataFlow::getData() {
    std::lock_guard<std::mutex> guard(mutex);
    return data;
}

std::vector<double> DataFlow::getYData() {
    std::lock_guard<std::mutex> guard(mutex);
    std::vector<double> yData;
    for (glm::vec2 point : data) {
        yData.push_back(point[1]);
    }
    return yData;
}

bool DataFlow::getRecordMode() {
    std::lock_guard<std::mutex> guard(mutex);
    return recordMode;
}

unsigned int DataFlow::getDataLength() {
    std::lock_guard<std::mutex> guard(mutex);
    return data.size();
}

