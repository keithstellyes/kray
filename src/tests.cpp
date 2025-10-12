#include <numbers>

#include "tuples.hpp"
#include "Light.hpp"
#include "Mat.hpp"
#include "Ray.hpp"
#include "World.hpp"

#include <gtest/gtest.h>


using namespace::kray;

const static double PI = std::numbers::pi;

TEST(Chapter1, p1)
{
    Point a(3, -2, 5);
    Vec3 b(-2, 3, 1);

    ASSERT_EQ(a + b, Point(1, 1, 6));

    Point p1 = Point(3, 2, 1);
    Point p2 = Point(5, 6, 7);
    ASSERT_EQ(p1 - p2, Vec3(-2, -4, -6));
    ASSERT_EQ(Point(3, 2, 1) - Vec3(5, 6, 7), Point(-2, -4, -6));
    ASSERT_EQ(Vec3(3, 2, 1) - Vec3(5, 6, 7), Vec3(-2, -4, -6));
    ASSERT_EQ(-Vec3(1, -2, 3), Vec3(-1, 2, -3));
    ASSERT_EQ(-Vec3(1, -2, 3), Vec3(-1, 2, -3));
    ASSERT_EQ(Vec3(1, -2, 3) * 3.5, Vec3(3.5, -7, 10.5));
    ASSERT_EQ(3.5 * Vec3(1, -2, 3), Vec3(3.5, -7, 10.5));
    ASSERT_EQ(Vec3(1, -2, 3) / 2, Vec3(.5, -1, 1.5));
    ASSERT_EQ(Vec3(1, 0, 0).magnitude(), 1);
    ASSERT_FLOAT_EQ(Vec3(1, 2, 3).magnitude(), sqrt(14));

}

TEST(Chapter1, p2)
{
    Vec3 vn = Vec3(1, 2, 3).normalize();
    ASSERT_FLOAT_EQ(vn.x, 1/sqrt(14));
    ASSERT_FLOAT_EQ(vn.z, 3/sqrt(14));

    ASSERT_EQ(Vec3(1, 2, 3).dot(Vec3(2, 3, 4)), 20);
    // no test for cross product, so used the calc on wolfram alpha
    ASSERT_EQ(Vec3(1, 2, 3).cross(Vec3(3, 4, 5)), Vec3(-2, 4, -2));
}

TEST(Chapter2, _)
{
    Color c1 = Color(.9, .6, .75) + Color(.7, .1, .25);
    ASSERT_FLOAT_EQ(c1.r, 1.6);
    ASSERT_FLOAT_EQ(c1.g, .7);
    ASSERT_FLOAT_EQ(c1.b, 1.0);

    Color c2 = Color(.9, .6, .75) - Color(.7, .1, .25);
    ASSERT_FLOAT_EQ(c2.r, .2);
    ASSERT_FLOAT_EQ(c2.g, .5);
    ASSERT_FLOAT_EQ(c2.b, .5);

    Color c3 = Color(.2, .3, .4) * 2;
    ASSERT_FLOAT_EQ(c3.r, .4);
    ASSERT_FLOAT_EQ(c3.g, .6);
    ASSERT_FLOAT_EQ(c3.b, .8);

    Color c4 = Color(1, .2, .4) * Color(.9, 1, .1);
    ASSERT_FLOAT_EQ(c4.r, .9);
    ASSERT_FLOAT_EQ(c4.g, .2);
    ASSERT_FLOAT_EQ(c4.b, .04);
}

TEST(Chapter3, MatrixConstruction)
{
    Mat4 m4({1, 2, 3, 4, 5.5, 6.5, 7.5, 8.5, 9, 10, 11, 12, 13.5, 14.5, 15.5, 16.5});
    ASSERT_EQ(m4[0][0], 1);
    ASSERT_EQ(m4[0][3], 4);
    ASSERT_EQ(m4[3][0], 13.5);
    ASSERT_EQ(m4[3][2], 15.5);

    Mat2 m2({-3, 5, 1, -2});
    ASSERT_EQ(m2[0][1], 5);
    ASSERT_EQ(m2[1][1], -2);

    Mat3 m3({-3, 5, 0, 1, -2, -7, 0, 1, 1});
    ASSERT_EQ(m3[0][0], -3);
    ASSERT_EQ(m3[2][2], 1);
}

TEST(Chapter3, MatrixEquality)
{
    Mat4 a({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16});
    Mat4 b({99, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16});

    ASSERT_NE(a, b);
    b[0][0] = 1;
    ASSERT_EQ(a, b);
    Mat4 ai = a * Mat4::identity();
    ASSERT_EQ(ai, a);
}

TEST(Chapter4, MatrixMultiply)
{
    Mat4 m({1, 2, 3, 4, 2, 4, 4, 2, 8, 6, 4, 1, 0, 0, 0, 1});
    Point p(1, 2, 3);
    Point mp = m * p;
    ASSERT_EQ(mp.y, 24);
}

TEST(Chapter4, MatrixMisc)
{
    ASSERT_EQ(Mat4({0, 9, 3, 0, 9, 8, 0, 8, 1, 8, 5, 3, 0, 0, 5, 8}).transpose(),
            Mat4({0, 9, 1, 0, 9, 8, 8, 0, 3, 0, 5, 5, 0, 8, 3, 8}));
    ASSERT_EQ(Mat4::identity().transpose(), Mat4::identity());
    ASSERT_EQ(Mat2({1, 5, -3, 2}).determinant(), 17);
    ASSERT_EQ(Mat3({1, 5, 0, -3, 2, 7, 0, 6, -3}).submatrix(0, 2), Mat2({-3, 2, 0, 6}));
    ASSERT_EQ(Mat4({-6, 1, 1, 6, -8, 5, 8, 6, -1, 0, 8, 2, -7, 1, -1, 1}).submatrix(2, 1), Mat3({-6, 1, 6, -8, 8, 6, -7, -1, 1}));
    ASSERT_EQ(Mat3({3, 5, 0, 2, -1, -7, 6, -1, 5}).minor(1, 0), 25);
}

TEST(Chapter4, Cofactor)
{
    Mat3 wolfram = Mat3({1, 2, 3, 4, 5, 6, 7, 8, 9});
    ASSERT_EQ(wolfram.cofactor(0, 0), -3);
    ASSERT_EQ(wolfram.cofactor(0, 1), 6);
    ASSERT_EQ(wolfram.cofactor(0, 2), -3);
    ASSERT_EQ(wolfram.cofactor(1, 0), 6);
    ASSERT_EQ(wolfram.cofactor(1, 1), -12);
    ASSERT_EQ(wolfram.cofactor(1, 2), 6);
    ASSERT_EQ(wolfram.cofactor(2, 0), -3);
    ASSERT_EQ(wolfram.cofactor(2, 1), 6);
    ASSERT_EQ(wolfram.cofactor(2, 2), -3);

    ASSERT_EQ(wolfram.cofactorMat(), Mat3({-3, 6, -3, 6, -12, 6, -3, 6, -3}));

    Mat3 book = Mat3({3, 5, 0, 2, -1, -7, 6, -1, 5});
    ASSERT_EQ(book.cofactor(0, 0), -12);
    ASSERT_EQ(book.cofactor(1, 0), -25);

    ASSERT_EQ(Mat3({1, 2, 3, 3, 2, 1, 2, 1, 3}).determinant(), -12);
    ASSERT_EQ(Mat4({1, 1, 2, 3, 2, 42, 5, 6, 3, 7, 8, 9, 4, 10, 11, 13}).determinant(), 76);
}

TEST(Chapter4, Transpose)
{
    ASSERT_TRUE(Mat4({6, 4, 4, 4, 5, 5, 7, 6, 4, -9, 3, -7, 9, 1, 7, -6}).isInvertible());
    ASSERT_FALSE(Mat4({-4, 2, -2, -3, 9, 6, 2, 6, 0, -5, 1, -5, 0, 0, 0, 0}).isInvertible());

    Mat4 inv= Mat4({-5, 2, 6, -8, 1, -5, 1, 8, 7, 7, -6, -7, 1, -3, 7, 4}).invert();
    ASSERT_NEAR(inv[0][0], .21805, .00001);
    ASSERT_NEAR(inv[2][1], -.22368, .00001);
    ASSERT_NEAR(inv[3][3], .30639, .00001);

    Mat4 a({3, -9, 7, 3,
            3, -8, 2, -9,
            -4, 4, 4, 1,
            -6, 5, -1, 1});

    Mat4 b({8, 2, 2, 2,
            3, -1, 7, 0,
            7, 0, 5, 4,
            6, -2, 0, 5});
    Mat4 c = a * b;
    Mat4 cib = c * b.invert();
    ASSERT_FLOAT_EQ(cib[0][0], a[0][0]);
    for(int row = 0; row < 4; row++) {
        for(int col = 0; col < 4; col++) {
            ASSERT_NEAR(cib[row][col], a[row][col], .000001);
        }
    }
}

TEST(Chapter4, _)
{
    ASSERT_EQ(Mat4::translation(5, -3, 2) * Point(-3, 4, 5), Point(2, 1, 7));
    ASSERT_EQ(Mat4::translation(5, -3, 2).invert() * Point(-3, 4, 5), Point(-8, 7, 3));

    Vec3 v = Vec3(-3, 4, 5);
    Vec3 mv = Mat4::translation(5, -3, 2) * v;
    ASSERT_EQ(mv, v);

    ASSERT_EQ(Mat4::scaling(2, 3, 4) * Vec3(-4, 6, 8), Vec3(-8, 18, 32));
    ASSERT_EQ(Mat4::scaling(2, 3, 4) * Point(-4, 6, 8), Point(-8, 18, 32));
    ASSERT_EQ(Mat4::scaling(2, 3, 4).invert() * Vec3(-4, 6, 8), Vec3(-2, 2, 2));
    ASSERT_EQ(Mat4::scaling(-1, 1, 1) * Point(2, 3, 4), Point(-2, 3, 4));
}

TEST(Chapter4, xRotation)
{
    ASSERT_EQ(Mat4::rotX(PI / 4) * Point(0, 1, 0), Point(0, std::sqrt(2) / 2.0, std::sqrt(2)/2.0));
    Point theInverted = Mat4::rotX(PI / 4).invert() * Point(0, 1, 0);
    ASSERT_EQ(theInverted.x, 0);
    ASSERT_FLOAT_EQ(theInverted.y, std::sqrt(2) / 2.0);
    ASSERT_FLOAT_EQ(theInverted.z, -std::sqrt(2) / 2.0);

    Point pfq = Mat4::rotX(PI / 2) * Point(0, 1, 0);
    ASSERT_FLOAT_EQ(pfq.x, 0);
    ASSERT_NEAR(pfq.y, 0, .000001);
    ASSERT_FLOAT_EQ(pfq.z, 1);
}

TEST(Chapter4, yRotation)
{
    Point p(0, 0, 1);
    Mat4 hq = Mat4::rotY(PI/4);
    Mat4 fq = Mat4::rotY(PI/2);
    ASSERT_EQ(hq*p, Point(sqrt(2)/2, 0, sqrt(2)/2));
    Point fqp = fq*p;
    ASSERT_FLOAT_EQ(fqp.x, 1);
    ASSERT_NEAR(fqp.y, 0, .0000001);
    ASSERT_NEAR(fqp.z, 0, .0000001);
}

TEST(Chapter4, zRotation)
{
    Point p(0, 1, 0);
    Mat4 hq = Mat4::rotZ(PI/4);
    Mat4 fq = Mat4::rotZ(PI/2);
    ASSERT_EQ(hq*p, Point(-sqrt(2)/2, sqrt(2)/2, 0));
    Point fqp = fq*p;
    ASSERT_FLOAT_EQ(fqp.x, -1);
    ASSERT_NEAR(fqp.y, 0, .0000001);
    ASSERT_FLOAT_EQ(fqp.z, 0);
}

TEST(Chapter4, shearing)
{
    Mat4 m1 = Mat4::shearing(1, 0, 0, 0, 0, 0);
    ASSERT_EQ(m1 * Point(2, 3, 4), Point(5, 3, 4));
    Mat4 m2 = Mat4::shearing(0, 1, 0, 0, 0, 0);
    ASSERT_EQ(m2 * Point(2, 3, 4), Point(6, 3, 4));
    Mat4 m3 = Mat4::shearing(0, 0, 1, 0, 0, 0);
    ASSERT_EQ(m3 * Point(2, 3, 4), Point(2, 5, 4));
    Mat4 m4 = Mat4::shearing(0, 0, 0, 1, 0, 0);
    ASSERT_EQ(m4 * Point(2, 3, 4), Point(2, 7, 4));
    Mat4 m5 = Mat4::shearing(0, 0, 0, 0, 1, 0);
    ASSERT_EQ(m5 * Point(2, 3, 4), Point(2, 3, 6));
    Mat4 m6 = Mat4::shearing(0, 0, 0, 0, 0, 1);
    ASSERT_EQ(m6 * Point(2, 3, 4), Point(2, 3, 7));

}

TEST(Chapter4, chain)
{
    Mat4 a = Mat4::rotX(PI / 2);
    Mat4 b = Mat4::scaling(5, 5, 5);
    Mat4 c = Mat4::translation(10, 5, 7);
    Mat4 t = c*b*a;
    ASSERT_EQ(t * Point(1, 0, 1), Point(15, 0, 7));
}

TEST(Chapter5, BasicIntersections)
{
    Ray r(Point(0, 0, -5), Vec3(0, 0, 1));
    Shape s(ShapeType::Sphere);
    std::vector<Intersection> xs;
    xs.push_back(Intersection(4.0, s));
    xs.push_back(Intersection(6.0, s));
    ASSERT_EQ(r.intersect(s), xs);

    std::vector<Intersection> hxs;
    hxs.push_back(Intersection(-1, s));
    hxs.push_back(Intersection(1, s));
    ASSERT_EQ(hit(hxs), std::optional<Intersection>(Intersection(1, s)));
    std::vector<Intersection> nohits;
    nohits.push_back(Intersection(-2, s));
    nohits.push_back(Intersection(-1, s));
    ASSERT_EQ(hit(nohits), std::nullopt);
}

TEST(Chapter5, Transforms)
{
    Ray r(Point(1, 2, 3), Vec3(0, 1, 0));
    Ray r2 = r *Mat4::translation(3, 4, 5);
    ASSERT_EQ(r2, Ray(Point(4, 6, 8), Vec3(0, 1, 0)));
    ASSERT_EQ(r * Mat4::scaling(2, 3, 4), Ray(Point(2, 6, 12), Vec3(0, 3, 0)));
    Shape s(ShapeType::Sphere, Mat4::scaling(2, 2, 2));
    std::vector<Intersection> xs;
    xs.push_back(Intersection(3, s));
    xs.push_back(Intersection(7, s));
    ASSERT_EQ(Ray(Point(0, 0, -5), Vec3(0, 0, 1)).intersect(s), xs);
    Shape far(ShapeType::Sphere, Mat4::translation(5, 0, 0));
    ASSERT_EQ(Ray(Point(0, 0, -5), Vec3(0, 0, 1)).intersect(far).size(), 0);
}

TEST(Chapter6, normalAt)
{
    Shape s(ShapeType::Sphere);
    ASSERT_EQ(s.normalAt(Point(1, 0, 0)), Vec3(1, 0, 0));
    Vec3 n = s.normalAt(Point(3 * sqrt(3), 3*sqrt(3), 3*sqrt(3)));
    ASSERT_FLOAT_EQ(n.x, n.normalize().x);
    ASSERT_FLOAT_EQ(n.y, n.normalize().y);
    ASSERT_FLOAT_EQ(n.z, n.normalize().z);
}

TEST(Chapter6, normalAtTransformed)
{
    Shape s(ShapeType::Sphere);
    s.transform = Mat4::translation(0, 1, 0);
    Vec3 n = s.normalAt(Point(0, 1.70711, -.70711));
    Vec3 expectV = Vec3(0, 0.70711, -.70711);
    ASSERT_EQ(n.x, expectV.x);
    ASSERT_NEAR(n.y, expectV.y, .00001);
    ASSERT_NEAR(n.z, expectV.z, .00001);

    s.transform = Mat4::scaling(1, .5, 1) * Mat4::rotZ(PI / 5.0);
    n = s.normalAt(Point(0, sqrt(2)/2.0, -sqrt(2)/2.0));
    expectV = Vec3(0, .97014, -.24254);
    ASSERT_NEAR(n.x, expectV.x, .00001);
    ASSERT_NEAR(n.y, expectV.y, .00001);
    ASSERT_NEAR(n.z, expectV.z, .00001);
}

TEST(Chapter6, Reflect)
{
    ASSERT_EQ(Vec3(1, -1, 0).reflect(Vec3(0, 1, 0)), Vec3(1, 1, 0));
    Vec3 reflectOffSlantedSurface =Vec3(0, -1, 0).reflect(Vec3(sqrt(2)/2, sqrt(2)/2, 0));
    ASSERT_NEAR(reflectOffSlantedSurface.x, 1, .00001);
    ASSERT_NEAR(reflectOffSlantedSurface.y, 0, .00001);
    ASSERT_NEAR(reflectOffSlantedSurface.y, 0, .00001);
}

TEST(Chapter6, Lighting)
{
    Material m;
    Point p;
    Color c1 = doLight(m, PointLight(Point(0, 0, -10), Color(1, 1, 1)),
            p, Vec3(0, 0, -1), Vec3(0, 0, -1));
    float cf = 1.9;
    ASSERT_NEAR(c1.r, cf, .00001);
    ASSERT_NEAR(c1.g, cf, .00001);
    ASSERT_NEAR(c1.b, cf, .00001);

    Color c2 = doLight(m, PointLight(Point(0, 0, -10), Color(1, 1, 1)), p, Vec3(0, sqrt(2)/2.0, -sqrt(2)/2.0), Vec3(0, 0, -1));
    ASSERT_NEAR(c2.r, 1.0, .00001);
    ASSERT_NEAR(c2.g, 1.0, .00001);
    ASSERT_NEAR(c2.b, 1.0, .00001);

    Color c3 = doLight(m, PointLight(Point(0, 10, -10), Color(1, 1, 1)), p, Vec3(0, 0, -1), Vec3(0, 0, -1));
    cf = .7364;
    ASSERT_NEAR(c3.r, cf, .00001);
    ASSERT_NEAR(c3.g, cf, .00001);
    ASSERT_NEAR(c3.b, cf, .00001);

    Color c4 = doLight(m, PointLight(Point(0, 10, -10), Color(1, 1, 1)), p, Vec3(0, -sqrt(2)/2.0, -sqrt(2)/2.0), Vec3(0, 0, -1));
    cf = 1.6364;
    ASSERT_NEAR(c4.r, cf, .0001);
    ASSERT_NEAR(c4.g, cf, .0001);
    ASSERT_NEAR(c4.b, cf, .0001);

    Color c5 = doLight(m, PointLight(Point(0, 0, 10), Color(1, 1, 1)), p, Vec3(0, 0, -1), Vec3(0, 0, -1));
    ASSERT_NEAR(c5.r, .1, .00001);
    ASSERT_NEAR(c5.g, .1, .00001);
    ASSERT_NEAR(c5.b, .1, .00001);
}

TEST(Chapter7, WorldIntersect)
{
    World w;
    Shape s1, s2;
    s1.material.color = Color(.8, 1.0, .6);
    s1.material.diffuse = .7;
    s1.material.specular = .2;
    s2.transform = Mat4::scaling(.5, .5, .5);
    w.addShape(s1);
    w.addShape(s2);
    std::vector<Intersection> xs = Ray(Point(0, 0, -5), Vec3(0, 0, 1)).intersect(w);
}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
