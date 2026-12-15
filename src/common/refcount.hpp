/**
 * @file
 * @author Spencer Banasik
 * @relates RefCounter
 */
#ifndef COM_REFCOUNTER_HPP
#define COM_REFCOUNTER_HPP

#include <atomic>
#include <stdint.h>
#include <utility>

namespace com {
/**
 * @brief A reference counter
 * @author Spencer Banasik
 * @details My implementation of a reference counter, which
 * would be something similar to that in a shared pointer.
 */
class RefCounter {
  public:
    RefCounter() : counter(new std::atomic<uint32_t>(1)) {}
    ~RefCounter() { static_cast<void>(release()); }
    RefCounter(const RefCounter& other) : counter(other.counter) {
        if (counter)
            counter->fetch_add(1, std::memory_order_relaxed);
    }
    RefCounter(RefCounter&& other) noexcept : counter(std::exchange(other.counter, nullptr)) {}
    RefCounter& operator=(RefCounter other) {
        std::swap(counter, other.counter);
        return *this;
    }

    /**
     * @brief Drops the reference to the counter.
     * @author Spencer Banasik
     * @returns True if this was the last reference to the counter.
     */
    [[nodiscard]] bool release() noexcept {
        auto* old_ref = std::exchange(counter, nullptr); // Drop the reference

        if (!old_ref || old_ref->fetch_sub(1, std::memory_order_acq_rel) != 1) // Decrement counter
            return false;
        delete old_ref; // Release memory
        return true;
    }

  private:
    std::atomic<uint32_t>* counter;
};
} // namespace com
#endif
