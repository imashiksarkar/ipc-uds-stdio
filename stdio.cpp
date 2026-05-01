#include <iostream>
#include <unistd.h>
#include <string.h>

int main()
{
    int toNode[2];   // C++ → Node
    int fromNode[2]; // Node → C++

    pipe(toNode);
    pipe(fromNode);

    pid_t pid = fork();

    if (pid == 0)
    {
        // 👶 Child process = Node.js

        dup2(toNode[0], STDIN_FILENO);
        dup2(fromNode[1], STDOUT_FILENO);

        close(toNode[1]);
        close(fromNode[0]);

        execlp("node", "node", "stdio.js", nullptr);
    }

    // 👨 Parent process = C++

    close(toNode[0]);
    close(fromNode[1]);

    // send to Node
    const char *msg = "hello from C++\n";
    write(toNode[1], msg, strlen(msg));

    // read from Node
    char buffer[1024];
    // read(fromNode[0], buffer, sizeof(buffer));
    while (true)
    {
        char buffer[1024] = {0};
        int bytes = read(fromNode[0], buffer, sizeof(buffer) - 1);

        if (bytes > 0)
        {

            if (strncmp(buffer, "ping", 4) == 0)
            {
                msg = "pong\n";
                write(toNode[1], msg, strlen(msg));
            }
            std::cout << "From Node: " << buffer << std::endl;
        }
    }

    std::cout << "From Node: " << buffer << std::endl;

    return 0;
}