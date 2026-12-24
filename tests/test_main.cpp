// Run from the project root on macOS or Linux:
// c++ -std=c++17 main.cpp matrix.cpp complex.cpp -o /tmp/calculator
// c++ -std=c++17 tests/test_main.cpp -o /tmp/test_main
// /tmp/test_main /tmp/calculator

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <sys/wait.h>
#include <unistd.h>

namespace {
using std::string;
int total = 0;
int failed = 0;

void fatal(const char *operation) {
    std::perror(operation);
    std::exit(2);
}

string escaped(const string &text) {
    string result;
    for (char ch : text) {
        if (ch == '\n')
            result += "\\n";
        else
            result += ch;
    }
    return "\"" + result + "\"";
}

// Run each case in a separate process so crashes and hangs fail just that case.
void check(const char *app, const string &input, const string &expected = "ERROR") {
    ++total;
    using File = std::unique_ptr<FILE, decltype(&std::fclose)>;
    File in(std::tmpfile(), std::fclose);
    File out(std::tmpfile(), std::fclose);
    if (!in || !out)
        fatal("tmpfile");
    if (std::fputs(input.c_str(), in.get()) == EOF ||
        std::fseek(in.get(), 0, SEEK_SET) != 0)
        fatal("prepare input");

    pid_t child = fork();
    if (child < 0)
        fatal("fork");
    if (child == 0) {
        if (dup2(fileno(in.get()), STDIN_FILENO) < 0 ||
            dup2(fileno(out.get()), STDOUT_FILENO) < 0)
            _exit(126);
        alarm(5);
        execl(app, app, static_cast<char *>(nullptr));
        _exit(127);
    }

    int status;
    while (waitpid(child, &status, 0) < 0) {
        if (errno != EINTR)
            fatal("waitpid");
    }
    std::rewind(out.get());
    string actual;
    for (int ch; (ch = std::fgetc(out.get())) != EOF;)
        actual += static_cast<char>(ch);
    if (std::ferror(out.get()))
        fatal("read output");

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0 && actual == expected + "\n")
        return;

    ++failed;
    std::cerr << "FAIL input " << escaped(input) << ", expected "
              << escaped(expected + "\n") << ", got " << escaped(actual);
    if (WIFSIGNALED(status))
        std::cerr << ", signal " << WTERMSIG(status);
    else if (WIFEXITED(status))
        std::cerr << ", exit " << WEXITSTATUS(status);
    std::cerr << '\n';
}

void testOperations(const char *app) {
    check(app, "[1 2;3 4]\n+\n[5 6;7 8]\n", "[6 8;10 12]");
    check(app, "[1 2]\n-\n[3 1]\n", "[-2 1]");
    check(app, "[1 2 3;4 5 6]\n*\n[1;2;3]\n", "[14;32]");
    check(app, "[2 8]\n/\n[2 0;0 4]\n", "[1 2]");
    check(app, "[1 2;3 4]\n^\n2\n", "[7 10;15 22]");
    check(app, "[2]\n^\n12\n", "[4096]");
    check(app, "[2]\n^\n001\n", "[2]");
    check(app, "[1 2;3 4]\nT\n", "[1 3;2 4]");
    check(app, "[1 2;3 4]\nD\n", "-2");
    check(app, "[1 2;3 4]\nI\n", "[-2 1;1.5 -0.5]");
    check(app, " \t[i  3-2i]  \nT\n", "[1i;3-2i]");
    check(app, "[1+i]\n*\n[1-i]\n", "[2]");
    check(app, "[3]\n+\n[4]", "[7]"); // EOF without a final newline
}

void testInvalidInput(const char *app) {
    for (const char *input : {"", "\nT\n", "[1 2;3]\nT\n", "[abc]\nD\n",
                              "[1]\n", "[1]\n\n", "[1]\nX\n", "[1]\n++\n",
                              "[1]\nT extra\n"})
        check(app, input);
    check(app, "[" + string(45, '9') + "]\nT\n");

    for (char op : string("+-*/")) {
        for (const char *operand : {"", "[abc]\n", "[1 2;3]\n"})
            check(app, string("[1]\n") + op + "\n" + operand);
    }

    for (const string exponent : {"", "\n", "0\n", "-1\n", "2.5\n",
                                  "2x\n", "4294967297\n"})
        check(app, "[2]\n^\n" + exponent);
}

void testOperationErrors(const char *app) {
    check(app, "[1]\n+\n[1 2]\n");
    check(app, "[1]\n-\n[1 2]\n");
    check(app, "[1 2]\n*\n[1]\n");
    check(app, "[1]\n/\n[0]\n");
    check(app, "[1 2]\n^\n2\n");
    check(app, "[1 2]\nD\n");
    check(app, "[1 2]\nI\n");
    check(app, "[1 2;2 4]\nI\n");
}
} // namespace

int main(int argc, char **argv) {
    const char *app = argc > 1 ? argv[1] : "./app";
    if (access(app, X_OK) != 0)
        fatal(app);
    testOperations(app);
    testInvalidInput(app);
    testOperationErrors(app);
    std::cout << total - failed << "/" << total << " CLI tests passed\n";
    return failed == 0 ? 0 : 1;
}
