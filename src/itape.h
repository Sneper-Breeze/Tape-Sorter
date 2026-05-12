#pragma once

class ITape {
public:
    virtual ~ITape() = default;

    virtual int read() = 0;
    virtual void write(int value) = 0;
    virtual void rewind() = 0;
    virtual void shift(int direction) = 0;
    virtual size_t position() const = 0;
    virtual size_t size() const = 0;
};
