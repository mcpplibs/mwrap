#include <readerwriterqueue.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.readerwriterqueue enqueues and dequeues", tag{"compat"}, [] {
    moodycamel::ReaderWriterQueue<int> q(8);
    expect(q.enqueue(7));
    int out = 0;
    expect(q.try_dequeue(out));
    expect(eq(out, 7));
}};
