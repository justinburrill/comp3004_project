#include <QString>

float clamp(float val, float low, float high) {
    if (val > high) {
        return high;
    } else if (val < low) {
        return low;
    } else {
        return val;
    }
}

int min(int a, int b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}

QString format_float(float cost) {
    return QString::asprintf("%.2f", cost);
}
