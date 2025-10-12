#pragma once

#include <array>
#include <cmath>
#include <stdexcept>

#include "tuples.hpp"

namespace kray {
    class Mat2 {
        private:
            std::array<float, 4> data;
        public:
            constexpr Mat2() : Mat2({0}) {}
            constexpr Mat2(const std::array<float, 4> &data) : data(data) {}
            float *operator[](size_t index)
            {
                if(index > 1) {
                    throw std::runtime_error("Illegal index!");
                }
                return &(data[index * 2]);
            }
            constexpr friend bool operator ==(const Mat2 &lhs, const Mat2 &rhs)
            {
                return lhs.data == rhs.data;
            }
            constexpr friend bool operator !=(const Mat2 &lhs, const Mat2 &rhs)
            {
                return lhs.data != rhs.data;
            }
            constexpr float determinant()
            {
                Mat2 t = *this;
                return t[0][0] * t[1][1] - t[0][1] * t[1][0];
            }
    };

    class Mat3 {
        private:
            std::array<float, 9> data;
        public:
            constexpr Mat3() : Mat3({0}) {}
            constexpr Mat3(const std::array<float, 9> &data) : data(data) {}
            float *operator[](size_t index)
            {
                if(index > 2) {
                    throw std::runtime_error("Illegal index!");
                }
                return &(data[index * 3]);
            }
            constexpr friend bool operator ==(const Mat3 &lhs, const Mat3 &rhs)
            {
                return lhs.data == rhs.data;
            }
            constexpr friend bool operator !=(const Mat3 &lhs, const Mat3 &rhs)
            {
                return lhs.data != rhs.data;
            }
            constexpr Mat2 submatrix(int rowExclude, int colExclude) const
            {
                Mat2 m;
                Mat3 t = *this;
                int rowSub = 0;
                for(int row = 0; row < 3; row++) {
                    if(row == rowExclude) {
                        continue;
                    }
                    int colSub = 0;
                    for(int col = 0; col < 3; col++) {
                        if(col == colExclude) {
                            continue;
                        }
                        m[rowSub][colSub] = t[row][col];
                        colSub++;
                    }
                    rowSub++;
                }
                return m;
            }
            constexpr float minor(int rowExclude, int colExclude) const
            {
                return submatrix(rowExclude, colExclude).determinant();
            }
            constexpr float cofactor(int rowExclude, int colExclude) const
            {
                if((rowExclude + colExclude) & 1) {
                    return -minor(rowExclude, colExclude);
                } else {
                    return minor(rowExclude, colExclude);
                }
            }
            // book doesn't saw we need to do this, but it seems more inline
            // with online examples
            constexpr Mat3 cofactorMat() const
            {
                Mat3 result;
                for(int row = 0; row < 3; row++) {
                    for(int col = 0; col < 3; col++) {
                        result[row][col] = cofactor(row, col);
                    }
                }
                return result;
            }
            constexpr float determinant() const
            {
                float d = 0;
                Mat3 t = *this;
                for(int col = 0; col < 3; col++) {
                    d += t[0][col] * cofactor(0, col);
                }
                return d;
            }
    };

    class Mat4 {
        private:
            std::array<float, 16> data;
        public:
            constexpr Mat4() : Mat4({0}) {}
            constexpr Mat4(const std::array<float, 16> &data) : data(data) {}
            constexpr static Mat4 identity()
            {
                return Mat4({1, 0, 0, 0,
                        0, 1, 0, 0,
                        0, 0, 1, 0,
                        0, 0, 0, 1});
            }

            constexpr static Mat4 translation(float x, float y, float z)
            {
                Mat4 result = Mat4::identity();
                result[0][3] = x;
                result[1][3] = y;
                result[2][3] = z;
                return result;
            }

            constexpr static Mat4 scaling(float x, float y, float z)
            {
                Mat4 m = Mat4::identity();
                m[0][0] = x;
                m[1][1] = y;
                m[2][2] = z;
                return m;
            }

            constexpr static Mat4 rotX(float radians)
            {
                Mat4 m = Mat4::identity();
                m[1][1] = std::cos(radians);
                m[1][2] = -std::sin(radians);
                m[2][1] = std::sin(radians);
                m[2][2] = std::cos(radians);
                return m;
            }

            constexpr static Mat4 rotY(float radians)
            {
                Mat4 m = Mat4::identity();
                m[0][0] = cos(radians);
                m[0][2] = sin(radians);
                m[2][0] = -sin(radians);
                m[2][2] = cos(radians);
                return m;
            }

            constexpr static Mat4 rotZ(float radians)
            {
                Mat4 m = Mat4::identity();
                m[0][0] = cos(radians);
                m[0][1] = -sin(radians);
                m[1][0] = sin(radians);
                m[1][1] = cos(radians);
                return m;
            }

            constexpr static Mat4 shearing(float xy, float xz, float yx, float yz, float zx, float zy)
            {
                Mat4 m = Mat4::identity();
                m[0][1] = xy;
                m[0][2] = xz;
                m[1][0] = yx;
                m[1][2] = yz;
                m[2][0] = zx;
                m[2][1] = zy;
                return m;
            }

            const float *operator[](size_t index) const
            {
                if(index > 3) {
                    throw std::runtime_error("Illegal index!");
                }
                return &(data[index * 4]);
            }

            float *operator[](size_t index)
            {
                if(index > 3) {
                    throw std::runtime_error("Illegal index!");
                }
                return &(data[index * 4]);
            }

            constexpr friend bool operator ==(const Mat4 &lhs, const Mat4 &rhs)
            {
                return lhs.data == rhs.data;
            }
            constexpr friend bool operator !=(const Mat4 &lhs, const Mat4 &rhs)
            {
                return lhs.data != rhs.data;
            }
            constexpr friend Mat4 operator *(const Mat4 &lhs, const Mat4 &rhs)
            {
                Mat4 result;
                for(int row = 0; row < 4; row++) {
                    for(int col = 0; col < 4; col++) {
                        result[row][col] = lhs[row][0] * rhs[0][col] +
                            lhs[row][1] * rhs[1][col] +
                            lhs[row][2] * rhs[2][col] +
                            lhs[row][3] * rhs[3][col];
                    }
                }
                return result;
            }
            constexpr Mat4 transpose() const
            {
                Mat4 transposed;
                Mat4 t = *this;
                for(int row = 0; row < 4; row++) {
                    for(int col = 0; col < 4; col++) {
                        transposed[col][row] = t[row][col];
                    }
                }

                return transposed;
            }
            constexpr float minor(int rowExclude, int colExclude) const
            {
                return submatrix(rowExclude, colExclude).determinant();
            }

            constexpr float cofactor(int rowExclude, int colExclude) const
            {
                if((rowExclude + colExclude) & 1) {
                    return -minor(rowExclude, colExclude);
                } else {
                    return minor(rowExclude, colExclude);
                }
            }
            constexpr float determinant() const
            {
                float d = 0;
                Mat4 t = *this;
                for(int col = 0; col < 4; col++) {
                    d += t[0][col] * cofactor(0, col);
                }
                return d;
            }

            constexpr bool isInvertible() const
            {
                return determinant() != 0;
            }

            constexpr Mat4 invert() const
            {
                if(!isInvertible()) {
                    throw std::runtime_error("Tried to invert a non invertible matrix!");
                }
                Mat4 result;
                for(int row = 0; row < 4; row++) {
                    for(int col = 0; col < 4; col++) {
                        float c = cofactor(row, col);
                        // transpose by swapping row and col
                        result[col][row] = c / determinant();
                    }
                }
                return result;
            }

            constexpr friend Vec3 operator *(const Mat4 &lhs, const Vec3 &rhs)
            {
                Vec3 result;
                // lhs[0...2][3] is not added because we extend vec3 to a 4 element tuple
                // but the last element is 0, so it cancels out.
                // that's why when it's a point, it gets added in
                result.x = lhs[0][0] * rhs.x + lhs[0][1] * rhs.y + lhs[0][2] * rhs.z;
                result.y = lhs[1][0] * rhs.x + lhs[1][1] * rhs.y + lhs[1][2] * rhs.z;
                result.z = lhs[2][0] * rhs.x + lhs[2][1] * rhs.y + lhs[2][2] * rhs.z;
                return result;

            }
            constexpr friend Point operator *(const Mat4 &lhs, const Point &rhs)
            {
                Point result;
                result.x = lhs[0][0] * rhs.x + lhs[0][1] * rhs.y + lhs[0][2] * rhs.z + lhs[0][3];
                result.y = lhs[1][0] * rhs.x + lhs[1][1] * rhs.y + lhs[1][2] * rhs.z + lhs[1][3];
                result.z = lhs[2][0] * rhs.x + lhs[2][1] * rhs.y + lhs[2][2] * rhs.z + lhs[2][3];
                return result;
            }

            constexpr Mat3 submatrix(int rowExclude, int colExclude) const
            {
                Mat3 m;
                Mat4 t = *this;
                int rowSub = 0;
                for(int row = 0; row < 4; row++) {
                    if(row == rowExclude) {
                        continue;
                    }
                    int colSub = 0;
                    for(int col = 0; col < 4; col++) {
                        if(col == colExclude) {
                            continue;
                        }
                        m[rowSub][colSub] = t[row][col];
                        colSub++;
                    }
                    rowSub++;
                }
                return m;
            }
            friend std::ostream& operator<<(std::ostream& os, const Mat4 &m) {
                os << '|' << m[0][0] << ' ' << m[0][1] << ' ' << m[0][2] << ' ' << m[0][3] << "|\n";
                os << '|' << m[1][0] << ' ' << m[1][1] << ' ' << m[1][2] << ' ' << m[1][3] << "|\n";
                os << '|' << m[2][0] << ' ' << m[2][1] << ' ' << m[2][2] << ' ' << m[2][3] << "|\n";
                os << '|' << m[3][0] << ' ' << m[3][1] << ' ' << m[3][2] << ' ' << m[3][3] << "|\n";


                return os;
            }


            class Row {
                // TODO probably better to do something other than a basic C pointer for the *operator
            };
    };
}
