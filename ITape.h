#ifndef ITAPE_H
#define ITAPE_H


class ITape {
public:
    virtual ~ITape() = default;
    virtual void moveLeft() = 0;
    virtual void moveRight() = 0;
    virtual int read() = 0;
    virtual void write(int value) = 0;
    virtual bool isEnd() const = 0;
    virtual int getSize() const = 0;
    virtual void resetToBegin() = 0;
    virtual void close() = 0;
};

#endif
