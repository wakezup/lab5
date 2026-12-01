#ifndef LAB5_FILEWORK_H_
#define LAB5_FILEWORK_H_

#include <cstddef>
#include <string>
#include <vector>

class FileWork {
 public:
  static constexpr std::size_t kToyNameSize = 100;

  struct Toy {
    char name[kToyNameSize];
    double price_rub;
    int min_age;
    int max_age;
  };

  static void FillTask1File(const std::string& file_name,
                            std::size_t value_count);
  static double FindMaxAbsOddIndexed(const std::string& file_name);

  static void FillTask2File(const std::string& file_name,
                            std::size_t value_count);
  static int CopyToArrayAndFindColumn(const std::string& file_name,
                                      std::size_t matrix_size,
                                      std::vector<int>& values);

  static void FillTask3File(const std::string& file_name,
                            std::size_t toy_count);
  static std::vector<std::string> FindToysForAgesFourToFive(
      const std::string& file_name);

  static void FillTask4File(const std::string& file_name,
                            std::size_t value_count);
  static double CalculateAverage(const std::string& file_name);

  static void FillTask5File(const std::string& file_name,
                            std::size_t value_count,
                            std::size_t values_per_line);
  static long long MultiplyOddElements(const std::string& file_name);

  static void CopyLinesWithoutLetters(const std::string& input_file_name,
                                      const std::string& output_file_name);
};

#endif  // LAB5_FILEWORK_H_