//
// async_sort.hpp
// ~~~~~~~~~~~~~~
//
// Copyright (c) 2003-2026 Christopher M. Kohlhoff (chris at kohlhoff dot com)
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef SERVICES_ASYNC_SORT_HPP
#define SERVICES_ASYNC_SORT_HPP

#include <boost/asio.hpp>
#include <algorithm>
#include <iterator>
#include <utility>
#include "worker_thread_service.hpp"

namespace services {

// Start an asynchronous sort of the given range, using the worker threads of
// the executor's execution context. The range must remain valid until the
// completion handler is invoked or destroyed.
template <boost::asio::execution::executor Executor,
    std::random_access_iterator Iterator,
    boost::asio::completion_token_for<void()> CompletionToken
      = boost::asio::default_completion_token_t<Executor>>
  requires std::sortable<Iterator>
auto async_sort(const Executor& ex, Iterator first, Iterator last,
    CompletionToken&& token = boost::asio::default_completion_token_t<Executor>())
{
  // Obtain the worker thread service from the executor's execution context.
  boost::asio::execution_context& context = boost::asio::query(ex, boost::asio::execution::context);
  auto& workers = boost::asio::use_service<worker_thread_service>(context);

  return boost::asio::async_initiate<CompletionToken, void()>(
      [](auto handler, const Executor& ex,
        worker_thread_service::executor_type workers_ex,
        Iterator first, Iterator last)
      {
        // Bind the handler's associated executor, defaulting to the supplied
        // one, so that the completion is delivered on that executor.
        auto handler_ex = boost::asio::get_associated_executor(handler, ex);

        // Run the sort on a worker thread. The post function maintains
        // outstanding work on the handler's executor until the completion is
        // delivered.
        boost::asio::post([first, last]{ std::sort(first, last); }, workers_ex,
            boost::asio::bind_executor(handler_ex, std::move(handler)));
      }, token, ex, workers.get_executor(), first, last);
}

} // namespace services

#endif // SERVICES_ASYNC_SORT_HPP
