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

    if (resize_pipe_[0] != -1) {
        close(resize_pipe_[0]);
        resize_pipe_[0] = -1;
    }

    if (resize_pipe_[1] != -1) {
        close(resize_pipe_[1]);
        resize_pipe_[1] = -1;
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
    if (pipe(resize_pipe_) != 0) {
        resize_pipe_[0] = -1;
        resize_pipe_[1] = -1;
        return;
    }

    setNonBlocking(resize_pipe_[0]);
    setNonBlocking(resize_pipe_[1]);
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
    resize_pending_ = 1;
    if (resize_pipe_[1] != -1) {
        const char marker = 'r';
        ssize_t written = write(resize_pipe_[1], &marker, 1);
        (void)written;
    }
}

void ResizeHandler::drainPipe() {
    if (resize_pipe_[0] == -1) {
        return;
    }

    char buffer[32];
    while (true) {
        ssize_t bytes_read = read(resize_pipe_[0], buffer, sizeof(buffer));
        if (bytes_read > 0) {
            continue;
        }

        if (bytes_read < 0 && (errno == EINTR)) {
            continue;
        }

        break;
    }

    resize_pending_ = 0;
}

int ResizeHandler::readFd() const {
    return resize_pipe_[0];
}

void ResizeHandler::consumePendingResize() {
    if (resize_pending_ == 0 && resize_pipe_[0] == -1) {
        return;
    }

    drainPipe();

    if (onResize_) {
        onResize_();
    }
}

} // namespace console