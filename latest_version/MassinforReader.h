#ifndef MASS_INFO_READER_H
#define MASS_INFO_READER_H

#include <string>
#include <tuple>
#include <fstream>
#include <sstream>
#include <iostream>

struct MassInfo {
    double integral;
    double mean;
    double sigma;
};

class MassInfoReader {
public:
    MassInfoReader(const std::string& filename) {
        std::ifstream infile(filename);
        if (!infile.is_open()) {
            throw std::runtime_error("Cannot open mass info file: " + filename);
        }

        std::string line;
        while (std::getline(infile, line)) {
            if (line.empty() || line[0] == '#') continue;

            std::stringstream ss(line);
            int MW, MN;
            double integ, mean, sigma;
            ss >> MW >> MN >> integ >> mean >> sigma;
            data_[std::make_pair(MW, MN)] = {integ, mean, sigma};
        }
    }

    MassInfo get(int MW, int MN) const {
        auto key = std::make_pair(MW, MN);
        if (data_.count(key) == 0) {
            throw std::runtime_error("No entry for MW=" + std::to_string(MW) + 
                                     " MN=" + std::to_string(MN));
        }
        return data_.at(key);
    }

private:
    std::map<std::pair<int,int>, MassInfo> data_;
};

#endif
