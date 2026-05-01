#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <sys/select.h>

int main()
{
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);

    sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, "/tmp/server.sock");

    if (connect(sock, (sockaddr *)&addr, sizeof(addr)) < 0)
    {
        std::cerr << "Connection failed\n";
        return 1;
    }

    std::cout << "Connected!\n";

    fd_set readfds;

    while (true)
    {
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);
        FD_SET(STDIN_FILENO, &readfds);

        int maxfd = std::max(sock, STDIN_FILENO) + 1;

        int activity = select(maxfd, &readfds, nullptr, nullptr, nullptr);

        if (activity < 0)
            continue;

        // 📩 Node → C++
        if (FD_ISSET(sock, &readfds))
        {
            char buffer[1024] = {0};
            int bytes = read(sock, buffer, sizeof(buffer) - 1);

            if (bytes <= 0)
            {
                std::cout << "Disconnected\n";
                break;
            }

            std::cout << "From Node: " << buffer << std::endl;
        }

        // ⌨️ User → Node
        if (FD_ISSET(STDIN_FILENO, &readfds))
        {
            std::string input;
            std::getline(std::cin, input);

            send(sock, input.c_str(), input.size(), 0);
        }
    }

    close(sock);
}