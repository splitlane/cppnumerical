// debug
template <typename T>
void print(T x, bool newline = true) {
    if (newline) {
        std::cout << x << std::endl;
    } else {
        std::cout << x << std::flush;
    }
}