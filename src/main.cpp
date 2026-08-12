#include "app/App.hpp"
#include <loguru.hpp>

int main(int argc, char *argv[]) {
  // Initialize Logging
  // This is not strictly necessary, but we get a timestamp first thing.
  // Will also detect verbosity level on command line as -v.
  loguru::init(argc, argv);

  //  try {
  App app;
  app.run();
  //  } catch (...) {
  //    throw;
  //  }

  return EXIT_SUCCESS;
}
