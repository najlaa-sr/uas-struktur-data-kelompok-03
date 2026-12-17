#include "searching.h"
#include <cctype>

namespace {

// Mengubah string menjadi huruf kecil secara manual
std::string toLowerManual(const std::string& text) {
    std::string hasil = text;
    for (std::size_t i = 0; i < hasil.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(hasil[i]);
        hasil[i] = static_cast<char>(std::tolower(ch));
    }
    return hasil;
}

// Mengecek apakah string kosong atau hanya berisi karakter spasi/whitespace
bool isBlankOrEmpty(const std::string& text) {
    if (text.empty()) {
        return true;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (std::isspace(ch) == 0) {
            return false;
        }
    }
    return true;
}

} // namespace

void sortShipmentsByIdManual(Shipment data[], int n) {
    if (data == nullptr || n <= 1) {
        return;
    }

    // Insertion Sort manual berdasarkan idPaket (ascending)
    for (int i = 1; i < n; ++i) {
        Shipment key = data[i];
        int j = i - 1;
        while (j >= 0 && data[j].idPaket > key.idPaket) {
            data[j + 1] = data[j];
            --j;
        }
        data[j + 1] = key;
    }
}

bool isSortedByIdPaket(const Shipment data[], int n) {
    if (data == nullptr || n < 0) {
        return false;
    }
    if (n <= 1) {
        return true;
    }

    for (int i = 1; i < n; ++i) {
        if (data[i - 1].idPaket > data[i].idPaket) {
            return false;
        }
    }
    return true;
}

int linearSearchByKotaTujuan(const Shipment data[], int n, const std::string& kotaTujuan,
                             Shipment outResults[], int maxResults) {
    if (n < 0 || (n > 0 && data == nullptr)) {
        return -1;
    }
    if (n == 0 || isBlankOrEmpty(kotaTujuan) || outResults == nullptr || maxResults <= 0) {
        return 0;
    }

    std::string targetLower = toLowerManual(kotaTujuan);
    int jumlahDitemukan = 0;

    for (int i = 0; i < n; ++i) {
        if (toLowerManual(data[i].kotaTujuan) == targetLower) {
            if (jumlahDitemukan < maxResults) {
                outResults[jumlahDitemukan] = data[i];
                ++jumlahDitemukan;
            }
        }
    }

    return jumlahDitemukan;
}

int linearSearchByStatus(const Shipment data[], int n, const std::string& status,
                           Shipment outResults[], int maxResults) {
    if (n < 0 || (n > 0 && data == nullptr)) {
        return -1;
    }
    if (n == 0 || isBlankOrEmpty(status) || outResults == nullptr || maxResults <= 0) {
        return 0;
    }

    std::string targetLower = toLowerManual(status);
    int jumlahDitemukan = 0;

    for (int i = 0; i < n; ++i) {
        if (toLowerManual(data[i].status) == targetLower) {
            if (jumlahDitemukan < maxResults) {
                outResults[jumlahDitemukan] = data[i];
                ++jumlahDitemukan;
            }
        }
    }

    return jumlahDitemukan;
}

int binarySearchByIdPaket(const Shipment data[], int n, const std::string& targetId) {
    if (data == nullptr || n <= 0 || isBlankOrEmpty(targetId)) {
        return -1;
    }
    if (!isSortedByIdPaket(data, n)) {
        return -1;
    }

    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (data[mid].idPaket == targetId) {
            return mid;
        } else if (data[mid].idPaket < targetId) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}