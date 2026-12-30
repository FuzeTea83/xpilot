#ifndef XPILOT_CORE_BYTE_BUFFER_HPP
#define XPILOT_CORE_BYTE_BUFFER_HPP

#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <stdint.h>

class ByteBuffer
{
    uint8_t *_buffer;
    uint16_t _capacity;
    uint16_t _limit;
    uint16_t _position;
    int32_t _mark;
    bool _ownsBuffer;

    ByteBuffer(uint8_t *const buff, const uint16_t capacity, const uint16_t offset = 0,
               const bool ownsBuffer = false)
        : _buffer(buff + offset),
          _capacity(capacity),
          _limit(capacity),
          _position(0),
          _mark(-1),
          _ownsBuffer(ownsBuffer) {}

    ByteBuffer(const ByteBuffer &copy, const uint16_t capacity, const uint16_t offset = 0)
        : _buffer(copy._buffer + std::min<uint16_t>(offset, copy._capacity)),
          _capacity(copy._limit <= offset
                        ? 0
                        : static_cast<uint16_t>(std::min<uint32_t>(copy._limit - offset, capacity))),
          _limit(_capacity),
          _position(0), _mark(-1), _ownsBuffer(false) {}

public:
    ByteBuffer(const ByteBuffer &copy) = delete;

    ByteBuffer &operator=(const ByteBuffer &copy) = delete;

    ByteBuffer(ByteBuffer &&other) noexcept
    {
        _buffer = other._buffer;
        _capacity = other._capacity;
        _limit = other._limit;
        _position = other._position;
        _mark = other._mark;
        _ownsBuffer = other._ownsBuffer;
        other._buffer = nullptr;
        other._ownsBuffer = false;
    }

    ByteBuffer &operator=(ByteBuffer &&other) noexcept
    {
        if (this != &other)
        {
            if (_ownsBuffer) { delete[] _buffer; }
            _buffer = other._buffer;
            _capacity = other._capacity;
            _limit = other._limit;
            _position = other._position;
            _mark = other._mark;
            _ownsBuffer = other._ownsBuffer;
            other._buffer = nullptr;
            other._ownsBuffer = false;
        }
        return *this;
    }

    ~ByteBuffer() { if (_ownsBuffer) { delete[] _buffer; } }

    static ByteBuffer *allocate(const uint16_t capacity)
    {
        return new ByteBuffer(new uint8_t[capacity], capacity, 0, true);
    }

    static ByteBuffer *wrap(uint8_t *const buffer, const uint16_t capacity, const uint16_t offset = 0)
    {
        return new ByteBuffer(buffer, capacity, offset, false);
    }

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
        std::memmove(_buffer, &_buffer[_position], _limit - _position);
        _position = _limit - _position;
        _limit = _capacity;
        _mark = -1;
    }

    template<typename T = uint8_t>
    uint16_t capacity() const { return _capacity / sizeof(T); }

    template<typename T = uint8_t>
    uint16_t limit() const { return _limit / sizeof(T); }

    template<typename T = uint8_t>
    uint16_t limit(const uint16_t newLimit)
    {
        const uint32_t requested = static_cast<uint32_t>(newLimit) * sizeof(T);

        if (requested <= _capacity)
        {
            _limit = static_cast<uint16_t>(requested);
            if (_position > _limit) { _position = _limit; }
            return 0;
        }

        return static_cast<uint16_t>(std::min<uint32_t>(requested - _capacity, UINT16_MAX));
    }

    uint16_t position() const { return _position; }

    template<typename T = uint8_t>
    uint16_t position(const uint16_t newPosition)
    {
        const uint32_t requested = static_cast<uint32_t>(newPosition) * sizeof(T);

        if (requested <= _limit)
        {
            _position = static_cast<uint16_t>(requested);
            return 0;
        }

        return static_cast<uint16_t>(std::min<uint32_t>(requested - _limit, UINT16_MAX));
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
        const uint32_t readSize = static_cast<uint32_t>(n) * sizeof(T);

        if (readSize <= _limit && _position <= _limit - readSize)
        {
            const T *const ptr = reinterpret_cast<T *>(_buffer + _position);
            _position = static_cast<uint16_t>(_position + readSize);

            return ptr;
        }

        throw std::out_of_range("ByteBuffer read exceeds available data");
    }


    template<typename T = uint8_t>
    const T *getAbsolute(const uint16_t position, const uint16_t n = 1) const
    {
        const uint32_t readSize = static_cast<uint32_t>(n) * sizeof(T);
        return position <= _limit && readSize <= _limit - position
                   ? reinterpret_cast<T *>(_buffer + position)
                   : nullptr;
    }

    template<typename T = uint8_t>
    bool putRelative(const T value)
    {
        if (sizeof(T) <= _limit && _position <= _limit - sizeof(T))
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
        const uint32_t writeSize = static_cast<uint32_t>(n) * sizeof(T);

        if (writeSize <= _limit && _position <= _limit - writeSize)
        {
            for (uint16_t i = 0; i < n; i += 1, _position += sizeof(T))
            {
                *reinterpret_cast<T *>(_buffer + _position) = values[i];
            }

            return 0;
        }

        return static_cast<uint16_t>(std::min<uint32_t>(_position + writeSize - _limit, UINT16_MAX));
    }

    template<typename T = uint8_t>
    bool putAbsolute(const uint16_t position, const T value)
    {
        if (sizeof(T) <= _limit && position <= _limit - sizeof(T))
        {
            *reinterpret_cast<T *>(_buffer + position) = value;
            return true;
        }

        return false;
    }

    template<class T>
    uint16_t putAbsolute(const uint16_t position, const T *const values, const uint16_t n)
    {
        const uint32_t writeSize = static_cast<uint32_t>(n) * sizeof(T);

        if (writeSize <= _limit && position <= _limit - writeSize)
        {
            for (uint16_t i = 0; i < n; i += 1)
            {
                *reinterpret_cast<T *>(_buffer + position + i * sizeof(T)) = values[i];
            }

            return 0;
        }

        const uint32_t requestedEnd = static_cast<uint32_t>(position) + writeSize;
        return static_cast<uint16_t>(std::min<uint32_t>(requestedEnd - _limit, UINT16_MAX));
    }
};

#endif // XPILOT_CORE_BYTE_BUFFER_HPP
