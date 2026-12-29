#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>
#include <filesystem>
#include <iostream>

using namespace std;

int main(int, char* argv[]) {
    struct timespec start;
    cout << "\nРодитель начал работу\n";

    int status = 0;

    cout << "РОДИТЕЛЬ - id свой: " << getpid() << "\n"
        << "РОДИТЕЛЬ - id родителя:" << getppid() << endl;

    error_code error;
    auto executable = filesystem::read_symlink("/proc/self/exe", error);
    if (error) {
        cerr << "/proc/self/exe: " << error.message() << endl;
        return 1;
    }
    string child = (executable.parent_path() / "child").string();
    pid_t pid = fork();

    if (pid == 0) {
        argv[0] = child.data();
        execv(child.c_str(), argv);
        perror("execv");
        _exit(127);
    }
    if (pid == -1) {
        perror("fork");
        return 1;
    }
    cout << "РОДИТЕЛЬ - id дочернего процесса: " << pid << endl;
    while (true) {
        pid_t result = waitpid(pid, &status, WNOHANG);
        if (result == pid) break;
        if (result == -1) {
            if (errno == EINTR) continue;
            perror("waitpid");
            return 1;
        }
        clock_gettime(CLOCK_REALTIME, &start);
        cout << "\nВремя ( секунды ): " << start.tv_sec << "\n\n";
        usleep(500000);
    }
    if (WIFSIGNALED(status)) {
        cerr << "Дочерний процесс завершён сигналом " << WTERMSIG(status) << endl;
        return 1;
    }
    if (!WIFEXITED(status)) return 1;
    cout << "Код завершения дочернего процесса: " << WEXITSTATUS(status) << "\n";

    cout << "Конец работы родителя\n";

    return WEXITSTATUS(status) == 127 ? 1 : 0;
}
