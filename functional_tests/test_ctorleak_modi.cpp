// [VERIFICATION] Keep construction limits, move diagnostics to stderr and record the expected throw explicitly.
#include "support/support.hpp"
#ifndef EIGEN_EXCEPTIONS
#error "This test requires C++ exceptions to verify the product failure path"
#endif

using namespace Eigen;

#line 3 "upstream/test/ctorleak.cpp"
#include <exception>  // std::exception

struct Foo
{
  static Index object_count;
  static Index object_limit;
  int dummy;

  Foo() : dummy(0)
  {
#ifdef EIGEN_EXCEPTIONS
    // TODO: Is this the correct way to handle this?
    if (Foo::object_count > Foo::object_limit) { std::cerr << "\nThrow!\n"; throw Foo::Fail(); }
#endif
	  std::cerr << '+';
    ++Foo::object_count;
  }

  ~Foo()
  {
	  std::cerr << '-';
    --Foo::object_count;
  }

  class Fail : public std::exception {};
};

Index Foo::object_count = 0;
Index Foo::object_limit = 0;

#undef EIGEN_TEST_MAX_SIZE
#define EIGEN_TEST_MAX_SIZE 3

static void constructor_cases()
#line 37 "upstream/test/ctorleak.cpp"
{
  typedef Matrix<Foo, Dynamic, Dynamic> MatrixX;
  typedef Matrix<Foo, Dynamic, 1> VectorX;

  Foo::object_count = 0;
  // The shared driver performs the original g_repeat loop.
  {
#line 43 "upstream/test/ctorleak.cpp"
    Index rows = internal::random<Index>(2,EIGEN_TEST_MAX_SIZE), cols = internal::random<Index>(2,EIGEN_TEST_MAX_SIZE);
    Foo::object_limit = rows*cols;
    {
    MatrixX r(rows, cols);
    Foo::object_limit = r.size()+internal::random<Index>(0, rows*cols - 2);
    std::cerr << "object_limit =" << Foo::object_limit << std::endl;
    bool raised = false;
    try
    {
#line 53 "upstream/test/ctorleak.cpp"
      if(internal::random<bool>()) {
        std::cerr <<       "\nMatrixX m(" << rows << ", " << cols << ");\n";
        MatrixX m(rows, cols);
      }
      else {
        std::cerr <<       "\nMatrixX m(r);\n";
        MatrixX m(r);
      }
    }
    catch (const Foo::Fail&) { raised = true; }
#line 62 "upstream/test/ctorleak.cpp"
    VERIFY(raised);
#line 66 "upstream/test/ctorleak.cpp"
    }
    VERIFY_IS_EQUAL(Index(0), Foo::object_count);

    {
      Foo::object_limit = (rows+1)*(cols+1);
      MatrixX A(rows, cols);
      VERIFY_IS_EQUAL(Foo::object_count, rows*cols);
      VectorX v=A.row(0);
      VERIFY_IS_EQUAL(Foo::object_count, (rows+1)*cols);
      v = A.col(0);
      VERIFY_IS_EQUAL(Foo::object_count, rows*(cols+1));
    }
    VERIFY_IS_EQUAL(Index(0), Foo::object_count);
  }
#line 81 "upstream/test/ctorleak.cpp"
}

#line 1 "test_ctorleak_modi.cpp (driver)"
// [VERIFICATION] Record the selected upstream checks using the shared runner.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("construction_and_cleanup", [] { constructor_cases(); });
    });
}
