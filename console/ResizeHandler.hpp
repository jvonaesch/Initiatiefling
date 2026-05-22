#ifndef CONSOLE_RESIZE_HANDLER_HPP
#define CONSOLE_RESIZE_HANDLER_HPP

#include <functional>
#include <signal.h>

namespace console {

class ResizeHandler {
public:
    using Callback = std::function<void()>;

    explicit ResizeHandler(Callback onResize);
    ~ResizeHandler();

    int readFd() const;
    void consumePendingResize();

private:
    static ResizeHandler *active_handler_;

    static void handleSigwinch(int signo);

    void registerSignalHandler();
    void unregisterSignalHandler();
    void setupPipe();
    void drainPipe();
    void requestResize();

    static int setNonBlocking(int fd);

    int resize_pipe_[2] = {-1, -1};
    volatile sig_atomic_t resize_pending_ = 0;
    Callback onResize_;
};

} // namespace console

#endif