#include <QApplication>
#include <cstdlib>
#include <ctime>

#include "main_window.h"

int main(int argc, char* argv[]) {
  std::srand(static_cast<unsigned int>(std::time(nullptr)));
  QApplication app(argc, argv);

  MainWindow window;
  window.show();

  return app.exec();
}
