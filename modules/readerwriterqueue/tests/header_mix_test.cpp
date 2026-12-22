#include <readerwriterqueue.h>

import std;
import mcpplibs.mwrap.readerwriterqueue;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <readerwriterqueue.h> and module name the same entities", tag{"mix"}, [] {
    moodycamel::ReaderWriterQueue<int> q(4);
    expect(q.enqueue(99));
    int v = 0;
    expect(q.try_dequeue(v));
    expect(eq(v, 99));
}};
