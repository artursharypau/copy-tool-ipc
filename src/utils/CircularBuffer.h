#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

#include <ios>
#include <vector>

class CircularBuffer
{
public:
    explicit CircularBuffer(std::size_t capacity);

    void push(std::pair<std::streamsize, std::vector<char>> item);
    std::pair<std::streamsize, std::vector<char>> pop();

    bool is_empty() const
    {
        return _size == 0;
    }

    bool is_full() const
    {
        return _size == _capacity;
    }

private:
    std::size_t _capacity;
    std::size_t _size;
    std::size_t _write_index;
    std::size_t _read_index;
    std::vector<std::pair<std::streamsize, std::vector<char>>> _buffer;
};

#endif
