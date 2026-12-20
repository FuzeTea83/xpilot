#ifndef XPILOT_CORE_BYTE_BUFFER_HPP
#define XPILOT_CORE_BYTE_BUFFER_HPP

#include <cstring>
#include <stdint.h>

class ByteBuffer
{
    uint8_t *_buffer;
    uint16_t _capacity;
    uint16_t _limit;
    uint16_t _position;
    int32_t _mark;

    ByteBuffer(uint8_t *const buff, const uint16_t capacity, const uint16_t offset, const uint16_t limit,
               const uint16_t position)
        : _buffer(buff + offset), _capacity(capacity), _limit(limit), _position(position), _mark(-1) {}

public:
    ByteBuffer(uint8_t *const buff, const uint16_t capacity, const uint16_t offset = 0)
        : _buffer(buff + offset), _capacity(capacity), _limit(capacity), _position(0), _mark(-1) {}


    ByteBuffer(const ByteBuffer &copy, const uint16_t capacity, const uint16_t offset = 0)
        : _buffer(copy._buffer + offset), _capacity(copy._capacity < capacity ? copy._capacity : capacity),
          _limit(_capacity),
          _position(0), _mark(-1) {}

    ByteBuffer(const ByteBuffer &copy) = delete;

    ByteBuffer &operator=(const ByteBuffer &copy) = delete;

    ByteBuffer(ByteBuffer &&other) noexcept
    {
        _buffer = other._buffer;
        _capacity = other._capacity;
        _limit = other._limit;
        _position = other._position;
        _mark = other._mark;
        other._buffer = nullptr;
    }

    ByteBuffer &operator=(ByteBuffer &&other) noexcept
    {
        if (this != &other)
        {
            delete[] _buffer;
            _buffer = other._buffer;
            _capacity = other._capacity;
            _limit = other._limit;
            _position = other._position;
            _mark = other._mark;
            other._buffer = nullptr;
        }
        return *this;
    }


    static ByteBuffer *allocate(const uint16_t capacity) { return new ByteBuffer(new uint8_t[capacity], capacity); }

    uint8_t *buffer(const uint16_t index = 0) const { return _buffer + index; }

    void clear()
    {
        _limit = _capacity;
        _position = 0;
        _mark = -1;
    }

    void flip()
    {
        _limit = _position;
        _position = 0;
        _mark = -1;
    }

    void rewind()
    {
        _position = 0;
        _mark = -1;
    }

    void compact()
    {
        std::memcpy(_buffer, &_buffer[_position], _limit - _position);
        _position = _limit - _position;
        _limit = _capacity;
        _mark = -1;
    }

    template<typename T = uint8_t>
    uint16_t capacity() const { return _capacity / sizeof(T); }

    template<typename T = uint8_t>
    uint16_t limit() const { return _limit / sizeof(T); }

    template<typename T = uint8_t>
    uint16_t limit(uint16_t newLimit)
    {
        newLimit *= sizeof(T);

        if (newLimit <= _capacity)
        {
            _limit = newLimit;
            return 0;
        }

        return newLimit - _capacity;
    }

    uint16_t position() const { return _position; }

    template<typename T = uint8_t>
    uint16_t position(uint16_t newPosition)
    {
        newPosition *= sizeof(T);

        if (newPosition < _limit)
        {
            _position = newPosition;
            return 0;
        }

        return newPosition - _limit + 1;
    }

    uint16_t mark() { return _mark = _position; }

    void reset() { _position = _mark == -1 ? 0 : _mark; }

    template<typename T = uint8_t>
    uint16_t remaining() const { return (_limit - _position) / sizeof(T); }

    template<typename T = uint8_t>
    bool hasRemaining() const { return static_cast<bool>(remaining<T>()); }

    template<typename T = uint8_t>
    const T *getRelative(const uint16_t n = 1)
    {
        const uint16_t readSize = n * sizeof(T);

        if (_position <= _limit - readSize)
        {
            T *const ptr = reinterpret_cast<T *>(_buffer + _position);
            _position += readSize;

            return ptr;
        }

        return nullptr;
    }


    template<typename T = uint8_t>
    const T *getAbsolute(const uint16_t position, const uint16_t n = 1) const
    {
        return position <= _limit - n * sizeof(T) ? reinterpret_cast<T *>(_buffer + position) : nullptr;
    }

    template<typename T = uint8_t>
    bool putRelative(const T value)
    {
        if (_position <= _limit - sizeof(T))
        {
            *reinterpret_cast<T *>(_buffer + _position) = value;
            _position += sizeof(T);
            return true;
        }

        return false;
    }

    template<class T>
    uint16_t putRelative(const T *const values, const uint16_t n)
    {
        const uint16_t write_size = n * sizeof(T);

        if (_position <= _limit - write_size)
        {
            for (uint16_t i = 0; i < n; i += 1, _position += sizeof(T))
            {
                *reinterpret_cast<T *>(_buffer + _position) = values[i];
            }

            return 0;
        }

        return _position + write_size - _limit;
    }

    template<typename T = uint8_t>
    bool putAbsolute(const uint16_t position, const T value)
    {
        if (position <= _limit - sizeof(T))
        {
            *reinterpret_cast<T *>(_buffer + position) = value;
            return true;
        }

        return false;
    }

    template<class T>
    uint16_t putAbsolute(const uint16_t position, const T *const values, const uint16_t n)
    {
        const uint16_t write_size = n * sizeof(T);

        if (position < _limit - write_size)
        {
            for (uint16_t i = 0; i < n; i += 1) *reinterpret_cast<T *>(_buffer + position + i * sizeof(T)) = values[i];

            return 0;
        }

        return _position + write_size - _limit;
    }
};

#endif // XPILOT_CORE_BYTE_BUFFER_HPP
