#include <Magick++.h>
#include <complex>
#include <iostream>
#include <cmath>
#include <array>
#include <cassert>

using Real = double;
using Complex = std::complex<Real>;

// ------------------------ Image --------------------------------------------
class Image: public Magick::Image {
public:
    Image(int width, Real xmin, Real xmax, Real ymin, Real ymax);
    Complex point(int hpos, int vpos) const;
private:
    Real _xmin, _xmax, _ymin, _ymax;

    static int calc_height(int width, Real xmin, Real xmax, Real ymin, Real ymax);
};

Image::Image(int width, Real xmin, Real xmax, Real ymin, Real ymax) :
        Magick::Image(Magick::Geometry(width, calc_height(width, xmin, xmax, ymin, ymax)), "white"),
        _xmin(xmin), _xmax(xmax), _ymin(ymin), _ymax(ymax)
{
}

Complex Image::point(int hpos, int vpos) const
{
    const int width = size().width();
    const int height = size().height();
    Real re = ((_xmax - _xmin) / (width - 1))  * hpos + _xmin;
    Real im = ((_ymax - _ymin) / (height - 1)) * vpos + _ymin;
    return Complex(re, im);
}

int Image::calc_height(int width, Real xmin, Real xmax, Real ymin, Real ymax)
{
    return int(((ymax - ymin) / (xmax - xmin)) * width);
}

// ------------------------ main ---------------------------------------------

Complex func(Complex z)
{
    return (Complex(2.0) * z * z * z + Complex(1.0)) / ((Complex(3.0) * z * z));
    //return (Complex(2.0) * z * z * z) / ((Complex(3.0) * z * z) - Complex(1.0));
}

struct Root {
    Complex root;
    Magick::ColorRGB color;
};

std::array<Root, 3> roots
    {{
        { Complex(1.0),                   Magick::ColorRGB(1.0, 0, 0) },
        { Complex(-0.5,  std::sqrt(3)/2), Magick::ColorRGB(0, 1.0, 0) },
        { Complex(-0.5, -std::sqrt(3)/2), Magick::ColorRGB(0, 0, 1.0) },
    }};

Magick::ColorRGB tune_color(Magick::ColorRGB color, int k, int kmax)
{
    double scale = 1;
    if (k < 7)
        scale = 1;
    else if (k < 10)
        scale = 0.8;
    else if (k < 20)
        scale = 0.5;
    else if (k < 75)
        scale = 0.2;
    else
        scale = 0.1;
    color.red(color.red() * scale);
    color.green(color.green() * scale);
    color.blue(color.blue() * scale);
    return color;
}

void draw_fractal(Image &img)
{
    const int width = img.size().width();
    const int height = img.size().height();
    const Real eps = 0.00001;
    const int kmax = 100;

    for (int hpos = 0; hpos < width; ++hpos) {
        for (int vpos = 0; vpos < height; ++vpos) {
            Complex z = img.point(hpos, vpos);
            bool converged = false;
            for (int k = 0; k <= kmax; ++k) {
                z = func(z);
                for (const auto& r : roots) {
                    if (std::norm(z - r.root) <= eps) {
                        img.pixelColor(hpos, vpos, tune_color(r.color, k, kmax));
                        converged = true;
                        break;
                    }
                }
                if (converged)
                    break;
            }
            // Colors the point black if it does not converge.
            if (!converged) {
                img.pixelColor(hpos, vpos, Magick::ColorRGB(0, 0, 0));
            }
        }
    }
}

int main(int argc, char **argv)
{
    double s = 1;
    Image img = Image(1024, -1.5*s, 1.5*s, -1.5*s, 1.5*s);
    draw_fractal(img);
    img.write("newton_basins.png");
    img.display();
}
