#include "can_helpers.hpp"

std::deque<can_message> buffer;

// Newest data goes to the front; oldest drops from the back
void add_data(const can_message &packet)
{
    if (buffer.size() >= CAN_BUFFER_SIZE)
    {
        buffer.pop_back(); // Drop oldest
    }
    buffer.push_front(packet); // Insert newest at front
}

// Read and remove the oldest data (from the back)
// Or use pop_front() if you want to read the newest first (LIFO)
can_message read_data(void)
{
    can_message val = buffer.back();
    buffer.pop_back();
    return val;
}
