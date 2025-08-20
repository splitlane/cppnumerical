#include <functional>
#include <memory>
#include "constants.cpp"

inline double differentiate_step(std::function<double(double)> f, double x, double dx = DEFAULT_DX) {
    return (f(x + dx) - f(x - dx)) / (2 * dx); // symmetrical
    // return (f(x + dx) - f(x)) / dx; // traditional
}

double integrate_lrect(std::function<double(double)> f, double a, double b, double dx = DEFAULT_DX) {
    double sum = 0;
    for (double x = a; x < b; x += dx) {
        sum += f(x) * dx;
    }
    return sum;
}

double integrate_rrect(std::function<double(double)> f, double a, double b, double dx = DEFAULT_DX) {
    double sum = 0;
    for (double x = a + dx; x < b + dx; x += dx) {
        sum += f(x) * dx;
    }
    return sum;
}

double integrate_trapezoid(std::function<double(double)> f, double a, double b, double dx = DEFAULT_DX) {
    double sum = 0;
    double last_left = f(a);
    for (double x = a + dx; x < b + dx; x += dx) {
        double right = f(x);
        sum += (right + last_left) / 2 * dx;
        last_left = right;
    }
    return sum;
}


double differentiate(std::function<double(double)> f, double x, double dx = DEFAULT_DX) {
    return differentiate_step(f, x, dx);
}
// has proper support for bounds like [0, -2]
double integrate(std::function<double(double)> f, double a, double b, double dx = DEFAULT_DX) {
    if (a > b) {
        return -integrate(f, b, a, dx);
    }

    return integrate_trapezoid(f, a, b, dx);
}



// convenience functions (cached)
std::function<double(double)> differentiate(std::function<double(double)> f) {
    return [f](double x) {
        return differentiate(f, x);
    };
}
std::function<double(double)> integrate(std::function<double(double)> f) {
    // cache all (slow)
    // auto cache = std::make_shared<std::map<double, double>>();
    // return [f, cache](double x) {
    //     double out = 0;
    //     auto it = cache->upper_bound(x);
    //     if (it == cache->begin()) {
    //         // unable to find
    //         out = integrate(f, 0, x);
    //     } else {
    //         // use previous precomputed to prevent O(n^2) when double integrating
    //         out = it->second + integrate(f, it->first, x);
    //     }

    //     // cache out
    //     if (it == cache->end() || it->first != x) {
    //         (*cache)[x] = out;
    //     }

    //     return out;
    // };

    // no cache (medum)
    // return [f](double x) {
    //     return integrate(f, 0, x);
    // };

    // one cache, choose between cache/no cache (blazingly fast)
    auto last_x = std::make_shared<double>(0);
    auto last_o = std::make_shared<double>(integrate(f, 0, *last_x));
    return [f, last_x, last_o](double x) {
        double o;
        // if (last_x <= x) {
        //     o = last_o + 
        // } else {
        //     o = integrate(f, 0, x);
        // }
        
        // choose shorter distance (0 -> x or last_x -> x)
        if (abs(*last_x - x) <= abs(x)) {
            o = *last_o + integrate(f, *last_x, x);
        } else {
            o = integrate(f, 0, x);
        }

        (*last_x) = x;
        (*last_o) = o;

        return o;
    };
};




// (min, max)
// std::pair<double, double> get_y_bounds(std::function<double(double)> f, double min_x, double max_x, double dx = DEFAULT_DX) {
//     double min_y = f(min_x);
//     double max_y = min_y;
//     for (double x = min_x; x < max_x; x += dx) {
//         double y = f(x);
//         min_y = std::min(min_y, y);
//         max_y = std::max(max_y, y);
//     }
//     return std::make_pair(min_y, max_y);
// }