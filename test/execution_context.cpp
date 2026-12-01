//
// execution_context.cpp
// ~~~~~~~~~~~~~~~~~~~~~
//
// Copyright (c) 2003-2026 Christopher M. Kohlhoff (chris at kohlhoff dot com)
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//

// Disable autolinking for unit tests.
#if !defined(BOOST_ALL_NO_LIB)
#define BOOST_ALL_NO_LIB 1
#endif // !defined(BOOST_ALL_NO_LIB)

// Test that header file is self-contained.
#include <boost/asio/execution_context.hpp>

#include "unit_test.hpp"

//------------------------------------------------------------------------------

// execution_context_service_maker_test test
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// The following test checks that services created by a service maker are
// destroyed if the service maker subsequently throws an exception.

namespace execution_context_service_maker_test {

#if !defined(BOOST_ASIO_NO_EXCEPTIONS)

class counting_service : public boost::asio::execution_context::service
{
public:
  static boost::asio::execution_context::id id;

  counting_service(boost::asio::execution_context& ctx, int& count)
    : boost::asio::execution_context::service(ctx),
      count_(count)
  {
    ++count_;
  }

  ~counting_service()
  {
    --count_;
  }

private:
  void shutdown()
  {
  }

  int& count_;
};

boost::asio::execution_context::id counting_service::id;

class throwing_service_maker : public boost::asio::execution_context::service_maker
{
public:
  explicit throwing_service_maker(int& count)
    : count_(count)
  {
  }

  void make(boost::asio::execution_context& ctx) const
  {
    boost::asio::make_service<counting_service>(ctx, count_);
    throw 42;
  }

private:
  int& count_;
};

void test()
{
  int count = 0;

  try
  {
    boost::asio::execution_context ctx{throwing_service_maker(count)};
    BOOST_ASIO_ERROR("service maker did not throw");
  }
  catch (int)
  {
  }

  BOOST_ASIO_CHECK(count == 0);
}

#else // !defined(BOOST_ASIO_NO_EXCEPTIONS)

void test()
{
}

#endif // !defined(BOOST_ASIO_NO_EXCEPTIONS)

} // namespace execution_context_service_maker_test

//------------------------------------------------------------------------------

BOOST_ASIO_TEST_SUITE
(
  "execution_context",
  BOOST_ASIO_TEST_CASE(execution_context_service_maker_test::test)
)
