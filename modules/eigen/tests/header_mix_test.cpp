#include <Eigen/Dense>

import std;
import mcpplibs.mwrap.eigen;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <Eigen/Dense> and module name the same entities", tag{"mix"}, [] {
    Eigen::Matrix2d m = Eigen::Matrix2d::Identity() * 2.0;
    Eigen::Vector2d v(3.0, 4.0);
    expect(std::abs((m * v).norm() - 10.0) < 1e-12);
}};
