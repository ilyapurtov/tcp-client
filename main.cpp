#include <iostream>

#include "TcpClient.h"

static std::mutex mutex;
int main() {
  TcpClient client("127.0.0.1", "8080");

  client.pollMessages([&](const std::string_view message) {
    std::lock_guard guard(mutex);
    std::cout << message << std::endl;
  });


  std::string msg;
  do {
    std::getline(std::cin, msg);
    if (!client.sendMessage(msg)) {
      break;
    }
  } while (!msg.empty());
  system("pause");
  client.disconnect();
  return 0;
}
