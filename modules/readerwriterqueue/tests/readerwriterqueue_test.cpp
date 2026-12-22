import std;
import mcpplibs.mwrap.readerwriterqueue;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest rwq_basic{"ReaderWriterQueue enqueue, peek, pop, and size_approx", tag{"rwq"}, [] {
    moodycamel::ReaderWriterQueue<int> q(4);
    expect(eq(q.size_approx(), std::size_t{0}));
    for (int i = 0; i < 10; ++i) {
        expect(q.enqueue(i));
    }
    expect(q.peek() != nullptr);
    expect(eq(*q.peek(), 0));
    for (int i = 0; i < 10; ++i) {
        int v = -1;
        expect(q.try_dequeue(v));
        expect(eq(v, i));
    }
    int dummy = 0;
    expect(!q.try_dequeue(dummy));
}};

UTest rwq_blocking_and_spsc{"BlockingReaderWriterQueue transfers items across two threads", tag{"spsc"}, [] {
    moodycamel::BlockingReaderWriterQueue<int> q(16);
    constexpr int N = 200;
    std::jthread prod([&] {
        for (int i = 1; i <= N; ++i) {
            q.enqueue(i);
        }
    });
    long long sum = 0;
    for (int i = 0; i < N; ++i) {
        int v = 0;
        q.wait_dequeue(v);
        sum += v;
    }
    prod.join();
    expect(eq(sum, static_cast<long long>(N) * (N + 1) / 2));
}};

UTest rwq_circular_buffer{"BlockingReaderWriterCircularBuffer enforces capacity", tag{"cb"}, [] {
    moodycamel::BlockingReaderWriterCircularBuffer<int> cb(2);
    expect(cb.try_enqueue(10));
    expect(cb.try_enqueue(20));
    expect(!cb.try_enqueue(30));
    int v = 0;
    expect(cb.try_dequeue(v));
    expect(eq(v, 10));
    expect(cb.wait_dequeue_timed(v, std::chrono::milliseconds(50)));
    expect(eq(v, 20));
    expect(!cb.wait_dequeue_timed(v, std::chrono::milliseconds(5)));
}};
