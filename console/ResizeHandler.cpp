#include "ResizeHandler.hpp"

#include <cerrno>
#include <csignal>
#include <fcntl.h>
#include <unistd.h>

namespace console {

ResizeHandler *ResizeHandler::active_handler_ = nullptr;

ResizeHandler::ResizeHandler(Callback onResize)
    : onResize_(std::move(onResize)) {
    setupPipe();
    registerSignalHandler();
}

ResizeHandler::~ResizeHandler() {
    unregisterSignalHandler();

    if (pipe_[0] != -1) {
        close(pipe_[0]);
        pipe_[0] = -1;
    }

    if (pipe_[1] != -1) {
        close(pipe_[1]);
        pipe_[1] = -1;
    }
}

int ResizeHandler::setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) {
        return -1;
    }
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void ResizeHandler::setupPipe() {
    // NOTE: pipe creates two connected file descriptors: pipe_[0] for reading and pipe_[1] for writing
    if (pipe(pipe_) != 0) {
        pipe_[0] = -1;
        pipe_[1] = -1;
        return;
    }
    setNonBlocking(pipe_[0]);
    setNonBlocking(pipe_[1]);
}

void ResizeHandler::registerSignalHandler() {
    active_handler_ = this;
    std::signal(SIGWINCH, ResizeHandler::handleSigwinch);
}

void ResizeHandler::unregisterSignalHandler() {
    if (active_handler_ == this) {
        active_handler_ = nullptr;
    }
    std::signal(SIGWINCH, SIG_DFL);
}

void ResizeHandler::handleSigwinch(int signo) {
    (void)signo;
    if (active_handler_ != nullptr) {
        active_handler_->requestResize();
    }
}

void ResizeHandler::requestResize() {
    pending_ = 1;
    if (pipe_[1] != -1) {
        const char marker = 'r';
        ssize_t written = write(pipe_[1], &marker, 1);
        (void)written;
    }
}

void ResizeHandler::drainPipe() {
    if (pipe_[0] == -1) {
        return;
    }

    char buffer[32];
    while (true) {
        ssize_t bytes_read = read(pipe_[0], buffer, sizeof(buffer));
        if (bytes_read > 0) continue;
        if (bytes_read < 0 && (errno == EINTR)) continue;
        break;
    }
    pending_ = 0;
}

int ResizeHandler::readFd() const {
    return pipe_[0];
}

void ResizeHandler::consumePendingResize() {
    if (pending_ == 0 && pipe_[0] == -1) {
        return;
    }

    drainPipe();

    if (onResize_) {
        onResize_();
    }
}

} // namespace console