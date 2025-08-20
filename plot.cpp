#include <functional>
#include <iostream>
#include <cmath>

#include "pixel.cpp"





// get term size (AI)
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

// (row, column)
std::pair<int,int> get_terminal_size() {
#if defined(_WIN32) || defined(_WIN64)
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleScreenBufferInfo(h, &csbi)) {
        return {0, 0}; // failed
    }
    int cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    return {rows, cols};
#else
    struct winsize w{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
        return {0, 0}; // failed
    }
    return {w.ws_row, w.ws_col};
#endif
}






std::string plot(std::vector<std::pair<double, double>> points, double min_x, double max_x, double min_y, double max_y, double dx, double dy) {
    // now render
    int rows = (int) floor((max_y - min_y) / dy) + 1;
    int cols = (int) floor((max_x - min_x) / dx) + 1;
    std::vector<std::vector<char>> grid(rows, std::vector<char>(cols, ' '));

    for (auto p : points) {
        grid[rows-1 - (int) ((p.second - min_y) / dy)][(int) ((p.first - min_x) / dx)] = '*';
    }

    std::string o;

    for (int i = 0; i < grid.size(); i++) {
        const auto& row = grid[i];
        o.append(row.begin(), row.end());
        if (i != grid.size() - 1) {
            o += '\n';
        }
    }

    return o;
}

std::string plot_pixels(std::vector<std::pair<double, double>> points, double min_x, double max_x, double min_y, double max_y, double dx, double dy) {
    // now render
    int rows = (int) floor((max_y - min_y) / dy) + 1;
    int cols = (int) floor((max_x - min_x) / dx) + 1;
    std::vector<std::vector<bool>> grid(cols, std::vector<bool>(rows, false));

    for (auto p : points) {
        grid[(int) ((p.first - min_x) / dx)][rows-1 - (int) ((p.second - min_y) / dy)] = true;
    }

    return to_pixels(grid);
}

std::tuple<std::vector<std::pair<double, double>>, double, double> function_to_points(std::function<double(double)> f, double min_x, double max_x, double dx, double dy) {
    // now: just get all points
    std::vector<std::pair<double, double>> points;
    double min_y = f(min_x);
    double max_y = f(min_x);
    for (double x = min_x; x < max_x; x += dx) {
        double y = f(x);
        points.push_back(std::make_pair(x, y));
        min_y = std::min(min_y, y);
        max_y = std::max(max_y, y);
    }

    return {points, min_y, max_y};
}

std::string plot(std::function<double(double)> f, double min_x, double max_x, double dx, double dy) {
    auto [points, min_y, max_y] = function_to_points(f, min_x, max_x, dx, dy);

    return plot(points, min_x, max_x, min_y, max_y, dx, dy);
}
std::string plot_pixels(std::function<double(double)> f, double min_x, double max_x, double dx, double dy) {
    auto [points, min_y, max_y] = function_to_points(f, min_x, max_x, dx, dy);

    return plot_pixels(points, min_x, max_x, min_y, max_y, dx, dy);
}



void wait_enter() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}





// fit to terminal (str_size = (r, c))
std::tuple<double, double> get_y_bounds(std::function<double(double)> f, double min_x, double max_x, double dx) {
    double min_y = f(min_x);
    double max_y = f(min_x);
    for (double x = min_x; x < max_x; x += dx) {
        double y = f(x);
        min_y = std::min(min_y, y);
        max_y = std::max(max_y, y);
    }
    return {min_y, max_y};
}
double fit_dx(double min_x, double max_x, std::pair<int, int> str_size) {
    double dx = (max_x - min_x) / (str_size.second - 1);
    return dx;
}
double fit_dy(double min_y, double max_y, std::pair<int, int> str_size) {
    double dy = (max_y - min_y) / (str_size.first - 1);
    return dy;
}

std::tuple<double, double> fit_d(std::function<double(double)> f, double min_x, double max_x, double min_y, double max_y, std::pair<int, int> str_size) {
    double dx = fit_dx(min_x, max_x, str_size);
    double dy = (max_y - min_y) / (str_size.first - 1);

    return {dx, dy};
}
std::tuple<double, double> fit_d(std::function<double(double)> f, double min_x, double max_x, std::pair<int, int> str_size) {
    double dx = fit_dx(min_x, max_x, str_size);

    auto [min_y, max_y] = get_y_bounds(f, min_x, max_x, dx);

    double dy = (max_y - min_y) / (str_size.first - 1);

    return {dx, dy};
}
std::string fit_plot(std::function<double(double)> f, double min_x, double max_x, std::pair<int, int> str_size) {
    auto [dx, dy] = fit_d(f, min_x, max_x, str_size);

    return plot(f, min_x, max_x, dx, dy);
}
std::string fit_plot_pixels(std::function<double(double)> f, double min_x, double max_x, std::pair<int, int> str_size) {
    std::pair<int, int> pixels_size = {str_size.first * 4, str_size.second * 2};

    auto [dx, dy] = fit_d(f, min_x, max_x, pixels_size);

    return plot_pixels(f, min_x, max_x, dx, dy);
}


void print_plot(std::function<double(double)> f, double min_x, double max_x) {
    std::cout << fit_plot(f, min_x, max_x, get_terminal_size()) << std::endl;
}