#ifndef DAA_CSV_RESULTS_H
#define DAA_CSV_RESULTS_H

#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

inline bool writeCsv(const std::string& fileName, const std::string& headings,
                     const std::vector<int>& sizes,
                     const std::vector<std::vector<double>>& columns, int precision = 6) {
    std::ofstream csv(fileName);
    if (!csv) {
        return false;
    }

    csv << headings << '\n' << std::fixed << std::setprecision(precision);
    // The first column is the input size. The rest come from the plotted data.
    for (int row = 0; row < static_cast<int>(sizes.size()); row++) {
        csv << sizes[row];
        for (int col = 0; col < static_cast<int>(columns.size()); col++) {
            csv << ',' << columns[col][row];
        }
        csv << '\n';
    }

    csv.close();
    return static_cast<bool>(csv);
}

#endif
