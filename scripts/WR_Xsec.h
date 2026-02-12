#ifndef WR_XSEC_H
#define WR_XSEC_H

#include <map>
#include <fstream>
#include <iostream>

struct WRKey {
    int mWR;
    int mN;

    bool operator<(const WRKey& other) const {
        return (mWR < other.mWR) ||
              (mWR == other.mWR && mN < other.mN);
    }
};

static std::map<WRKey, double> wrXsecMap;

/// Load from wr_xsec_table.txt
inline void LoadWRXsec(const std::string& filename = "wr_xsec_table.txt")
{
    wrXsecMap.clear();

    std::ifstream infile(filename);
    if(!infile.is_open()) {
        std::cerr << "ERROR: Cannot open xsec table: " << filename << std::endl;
        return;
    }

    int mWR, mN;
    double xsec;
    while (infile >> mWR >> mN >> xsec) {
        wrXsecMap[{mWR, mN}] = xsec;
    }

    std::cout << "Loaded " << wrXsecMap.size() << " WR signal xsecs.\n";
}

/// Query function
inline double GetXsec(int mWR, int mN)
{
    WRKey k{mWR, mN};
    if (wrXsecMap.count(k))
        return wrXsecMap[k];

    std::cerr << "WARNING: Xsec not found for MWR=" << mWR
              << " MN=" << mN << std::endl;
    return 0.0;
}

#endif
