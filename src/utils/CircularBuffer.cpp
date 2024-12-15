#include "CircularBuffer.h"

CircularBuffer::CircularBuffer(std::size_t capacity)
    : _capacity(capacity),
      _size(0),
      _write_index(0),
      _read_index(0),
      _buffer(std::vector<std::pair<std::streamsize, std::vector<char>>>(capacity))
{
}

void CircularBuffer::push(std::pair<std::streamsize, std::vector<char>> item)
{
    if (is_full())
    {
        _read_index = (_read_index + 1) % _capacity;
    }
    else
    {
        ++_size;
    }

    _buffer[_write_index] = std::move(item);
    _write_index = (_write_index + 1) % _capacity;
}

std::pair<std::streamsize, std::vector<char>> CircularBuffer::pop()
{
    if (is_empty())
    {
        throw std::out_of_range("buffer is empty");
    }

    std::pair<std::streamsize, std::vector<char>> item = std::move(_buffer[_read_index]);
    _read_index = (_read_index + 1) % _capacity;
    --_size;

    return item;
}
