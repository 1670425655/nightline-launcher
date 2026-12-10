#include "recovered_registry.h"
#include <iostream>
int main() {
  std::size_t n = 0;
  const auto* rows = gtav_recovered::symbols(n);
  std::cout << "recovered symbols: " << n << "\n";
  for (std::size_t i = 0; i < n && i < 24; ++i)
    std::cout << rows[i].binary << "\t" << rows[i].address << "\t" << rows[i].pretty << "\n";
}
