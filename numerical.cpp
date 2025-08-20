/*
numerical.cpp

numerical
- analysis
library

g++ -O3 -march=native -ffast-math -DNDEBUG numerical.cpp -o numerical

TODO:
- math parser (string -> function)
*/

#include <functional>
#include <iostream>
#include <cmath>
// #include <omp.h>




#include "debug.cpp"
#include "calculus.cpp"
#include "plot.cpp"






std::vector<std::string> split(std::string str, char separator) {
    std::vector<std::string> out;
    int start = 0;
    for (int i = 0; i < str.size(); i++) {
        char s = str[i];
        if (s == separator) {
            out.push_back(str.substr(start, i - start));
            start = i + 1;
        }
    }

    if (start < str.size()) {
        out.push_back(str.substr(start, str.size() - start));
    }

    return out;
}

void interactive_graph() {
    // std::function<double(double)> f;
    std::vector<std::function<double(double)>> functions;

    std::vector<std::string> out;

    bool welcome = true;
    double min_x = 0;
    double max_x = 10;
    while (true) {
        // body
        if (welcome) {
            std::cout << "Welcome to interactive graphing!" << std::endl;

            // enter equation
            functions.push_back([](double x) {
                return sin(x);
            });
            // functions.push_back([](double x) {
            //     return x*x;
            // });
            // functions.push_back([](double x) {
            //     double r = 1;
            //     if (x < r) {
            //         return sqrt(r*r-x*x);
            //     } else {
            //         return 0.0;
            //     }
            // });
            wait_enter();


            welcome = false;
        } 

        if (!welcome) {
            std::cout << "Graphing\t[" << min_x << ", " << max_x << "]" << std::endl;



            std::pair<int, int> str_size = get_terminal_size();
            str_size.first -= (6 + out.size());
            // print(fit_plot_pixels(f, min_x, max_x, s));

            // if using pixels
            str_size.first = str_size.first * 4;
            str_size.second = str_size.second * 2;


            if (functions.size() > 0) {
                double dx = fit_dx(min_x, max_x, str_size);
                double min_y, max_y;
                
                for (int i = 0; i < functions.size(); i++) {
                    auto& f = functions[i];
                    auto [min_y2, max_y2] = get_y_bounds(f, min_x, max_x, dx);
                    if (i == 0) {
                        min_y = min_y2;
                        max_y = max_y2;
                    } else {
                        min_y = std::min(min_y, min_y2);
                        max_y = std::max(max_y, max_y2);
                    }
                }
                
                double dy = fit_dy(min_y, max_y, str_size);
                std::vector<std::pair<double, double>> points;

                for (int i = 0; i < functions.size(); i++) {
                    auto [p, _, __] = function_to_points(functions[i], min_x, max_x, dx, dy);
                    points.insert(points.end(), p.begin(), p.end());
                }

                // print(plot(points, min_x, max_x, min_y, max_y, dx, dy));

                // if using pixels
                print(plot_pixels(points, min_x, max_x, min_y, max_y, dx, dy));
            } else {
                std::cout << "error: no functions entered" << std::endl;
            }


            
            std::cout << "Output:" << std::endl;
            
            for (int i = 0; i < out.size(); i++) {
                std::cout << out[i] << std::endl;
            }

            std::cout << std::endl;



            std::cout << "Enter command:" << std::endl;

            std::string command;
            std::getline(std::cin, command);

            std::vector<std::string> args = split(command, ' ');

            // specials
            if (args.size() >= 2) {
                if (args[0] == "new") {

                }
            }

            // normal
            if (args.size() == 1) {
                if (args[0] == "exit") {
                    break;
                }
            } else if (args.size() == 2) {
                if (args[0] == "min_x") {
                    double v = stod(args[1]);

                    if (v < max_x) {
                        min_x = v;
                    } else {
                        std::cout << "error: min_x should be less than max_x" << std::endl;
                    }
                } else if (args[0] == "max_x") {
                    double v = stod(args[1]);

                    if (v > min_x) {
                        max_x = v;
                    } else {
                        std::cout << "error: max_x should be greater than min_x" << std::endl;
                    }
                } else if (args[0] == "differentiate" || args[0] == "d") {
                    double i = stoi(args[1]);
                    functions.push_back(differentiate(functions[i]));
                } else if (args[0] == "integrate" || args[0] == "i") {
                    double i = stoi(args[1]);
                    functions.push_back(integrate(functions[i]));
                } else if (args[0] == "delete") {
                    double i = stoi(args[1]);
                    functions.erase(functions.begin() + i);
                }
            } else if (args.size() == 3) {
                if (args[0] == "differentiate" || args[0] == "d") {
                    int i = stoi(args[1]);
                    double x = stod(args[2]);
                    out.push_back("f" + std::to_string(i) + " x=" + std::to_string(x) + " derivative: " + std::to_string(differentiate(functions[i], x)));
                }
            } else if (args.size() == 4) {
                if (args[0] == "integrate" || args[0] == "i") {
                    int i = stoi(args[1]);
                    double a = stod(args[2]);
                    double b = stod(args[3]);
                    if (a < b) {
                        min_x = a;
                        max_x = b;
                        out.push_back("f" + std::to_string(i) + " x=[" + std::to_string(a) + " " + std::to_string(b) + "] integral: " + std::to_string(integrate(functions[i], a, b)));
                    } else {
                        std::cout << "error: b should be greater than a" << std::endl;
                    }
                }
            }
        }
    }
}




int main() {
    auto f = [](double x) {
        return sin(x);
    };
    auto fi = integrate(f);
    auto fii = integrate(fi);
    double s = 0;
    for (double i = 0; i < 3.14/2; i+=.1) {
        s += fi(i);
        print(fi(i));
    }
    print("Sum");
    print(s);
    print(fi(0));
    std::cout << integrate(fi, 0, 3.14/2) << std::endl;

    auto fd = differentiate(f);
    std::cout << fd(2) << std::endl;

    // print(plot(f, 0, 3.14*2, 0.1, 0.1));
    // print_plot_wait(f, 0, 3.14*2);
    interactive_graph();
}