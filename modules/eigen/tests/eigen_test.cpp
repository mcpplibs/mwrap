import std;
import mcpplibs.mwrap.eigen;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest eigen_dense_api{"Eigen solves linear systems, computes eigenvalues, and rotates vectors", tag{"eigen"}, [] {
    using namespace mcpplibs::mwrap::eigen::macros;
    expect(eq(EIGEN_MAJOR_VERSION, 5));
    expect(eq(EIGEN_MINOR_VERSION, 0));
    expect(eq(EIGEN_PATCH_VERSION, 1));
    expect(EIGEN_VERSION_AT_LEAST(5, 0, 1));
    expect(!EIGEN_VERSION_AT_LEAST(5, 1, 0));
    expect(EIGEN_PI > 3.14);

    Eigen::Matrix3d a;
    a << 3.0, 2.0, -1.0,
         2.0, -2.0, 4.0,
        -1.0, 0.5, -1.0;
    Eigen::Vector3d b(1.0, -2.0, 0.0);
    Eigen::Vector3d x = a.colPivHouseholderQr().solve(b);
    expect((a * x - b).norm() < 1e-10);

    Eigen::Matrix2d sym;
    sym << 2.0, 1.0,
           1.0, 2.0;
    Eigen::SelfAdjointEigenSolver<Eigen::Matrix2d> solver(sym);
    expect(std::abs(solver.eigenvalues()[0] - 1.0) < 1e-10);
    expect(std::abs(solver.eigenvalues()[1] - 3.0) < 1e-10);

    Eigen::AngleAxisd rot(EIGEN_PI / 2.0, Eigen::Vector3d::UnitZ());
    Eigen::Vector3d r = rot * Eigen::Vector3d::UnitX();
    expect((r - Eigen::Vector3d::UnitY()).norm() < 1e-10);
}};
