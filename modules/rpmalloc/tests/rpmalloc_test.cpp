import std;
import mcpplibs.mwrap.rpmalloc;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest rpmalloc_alloc_api{"rpmalloc, rpcalloc, rprealloc, rpaligned_alloc and rpfree round-trip", tag{"alloc"}, [] {
    expect(eq(rpmalloc_initialize(nullptr), 0));

    auto* a = static_cast<unsigned char*>(rpmalloc(100));
    expect(a != nullptr);
    expect(rpmalloc_usable_size(a) >= 100);
    std::memset(a, 0xAB, 100);
    a = static_cast<unsigned char*>(rprealloc(a, 512));
    expect(a != nullptr);
    expect(eq(a[0], static_cast<unsigned char>(0xAB)));
    expect(eq(a[99], static_cast<unsigned char>(0xAB)));
    rpfree(a);

    auto* z = static_cast<unsigned char*>(rpcalloc(16, 8));
    expect(z != nullptr);
    for (std::size_t i = 0; i < 128; ++i) {
        expect(eq(z[i], static_cast<unsigned char>(0)));
    }
    rpfree(z);

    void* al = rpaligned_alloc(64, 256);
    expect(al != nullptr);
    expect(eq(reinterpret_cast<std::uintptr_t>(al) % 64, std::uintptr_t{0}));
    rpfree(al);

    std::jthread worker([] {
        rpmalloc_thread_initialize();
        void* wp = rpmalloc(32);
        expect(wp != nullptr);
        rpfree(wp);
        rpmalloc_thread_finalize();
    });
    worker.join();

    rpmalloc_finalize();
}};
