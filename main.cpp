#include <iostream>
#include <httplib.h>

int main() {
    using namespace httplib;

    Server svr;

    int port = 8000;

    if (!svr.set_mount_point("/", "./www")) {
        std::cerr << "Failed to mount ./www directory" << std::endl;
        return 1;
    }

    if (!svr.set_mount_point("/media", "./media")) {
        std::cerr << "Failed to mount ./media directory" << std::endl;
        return 1;
    }

    std::cout << "HTTP server starting on port " << port << "..." << std::endl;
    std::cout << "Open http://localhost:" << port << " in your browser" << std::endl;

    svr.set_logger([](const Request& req, const Response& res) {
        std::cout << req.method << " " << req.path << " -> " << res.status << std::endl;
    });

    svr.listen("0.0.0.0", port);

    return 0;
}
