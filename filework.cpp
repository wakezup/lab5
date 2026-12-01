#include "filework.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "input.h"


namespace {

std::mt19937 CreateRandomEngine() {
  std::random_device random_device;
  return std::mt19937(random_device());
}

}  // namespace

void FileWork::FillTask1File(const std::string& file_name,
                             std::size_t value_count) {
  std::ofstream output = input::OpenBinaryOutput(file_name);
  std::mt19937 random_engine = CreateRandomEngine();
  std::uniform_real_distribution<double> distribution(-1000.0, 1000.0);
  for (std::size_t index = 0; index < value_count; ++index) {
    const double value = distribution(random_engine);
    output.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
  input::CheckOutput(output, file_name);
}

double FileWork::FindMaxAbsOddIndexed(const std::string& file_name) {
  std::ifstream input_file = input::OpenBinaryInput(file_name);
  double max_absolute_value = 0.0;
  double value = 0.0;
  std::size_t index = 1;
  while (input::ReadBinaryRecord(input_file, value, file_name)) {
    if (index % 2 == 1) {
      const double absolute_value = std::abs(value);
      if (absolute_value > max_absolute_value) {
        max_absolute_value = absolute_value;
      }
    }
    ++index;
  }
  return max_absolute_value;
}

void FileWork::FillTask2File(const std::string& file_name,
                             std::size_t value_count) {
  std::ofstream output = input::OpenBinaryOutput(file_name);
  std::mt19937 random_engine = CreateRandomEngine();
  std::uniform_int_distribution<int> distribution(-100, 100);
  for (std::size_t index = 0; index < value_count; ++index) {
    const int value = distribution(random_engine);
    output.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
  input::CheckOutput(output, file_name);
}

int FileWork::CopyToArrayAndFindColumn(const std::string& file_name,
                                       std::size_t matrix_size,
                                       std::vector<int>& values) {
  if (matrix_size == 0 ||
      matrix_size > static_cast<std::size_t>(
                        std::numeric_limits<int>::max() / 2)) {
    throw std::invalid_argument(
        "Размер матрицы должен быть положительным и не превышать "
        "допустимый размер.");
  }
  if (matrix_size >
      std::numeric_limits<std::size_t>::max() / matrix_size) {
    throw std::length_error("Размер массива для матрицы слишком велик.");
  }

  values.assign(matrix_size * matrix_size, 0);
  std::ifstream input_file = input::OpenBinaryInput(file_name);
  for (int& value : values) {
    if (!input::ReadBinaryRecord(input_file, value, file_name)) {
      break;
    }
  }

  std::vector<std::size_t> divisible_counts(matrix_size, 0);
  for (std::size_t row = 0; row < matrix_size; ++row) {
    for (std::size_t column = 0; column < matrix_size; ++column) {
      const int index_sum = static_cast<int>(row + 1 + column + 1);
      if (values[row * matrix_size + column] % index_sum == 0) {
        ++divisible_counts[column];
      }
    }
  }

  std::size_t max_count_column = 0;
  for (std::size_t column = 1; column < matrix_size; ++column) {
    if (divisible_counts[column] > divisible_counts[max_count_column]) {
      max_count_column = column;
    }
  }
  return static_cast<int>(max_count_column + 1);
}

void FileWork::FillTask3File(const std::string& file_name,
                             std::size_t toy_count) {
  std::ofstream output = input::OpenBinaryOutput(file_name);
  std::mt19937 random_engine = CreateRandomEngine();
  std::uniform_real_distribution<double> price_distribution(50.0, 5000.0);
  std::uniform_int_distribution<int> min_age_distribution(0, 8);
  std::uniform_int_distribution<int> age_range_distribution(0, 7);

  for (std::size_t index = 0; index < toy_count; ++index) {
    Toy toy{};
    const std::string toy_name = "Toy_" + std::to_string(index + 1);
    std::copy(toy_name.begin(), toy_name.end(), toy.name);
    toy.price_rub = price_distribution(random_engine);
    toy.min_age = min_age_distribution(random_engine);
    toy.max_age = toy.min_age + age_range_distribution(random_engine);
    output.write(reinterpret_cast<const char*>(&toy), sizeof(toy));
  }
  input::CheckOutput(output, file_name);
}

std::vector<std::string> FileWork::FindToysForAgesFourToFive(
    const std::string& file_name) {
  std::ifstream input_file = input::OpenBinaryInput(file_name);
  std::vector<std::string> toy_names;
  Toy toy{};
  while (input::ReadBinaryRecord(input_file, toy, file_name)) {
    if (!input::IsNullTerminated(toy.name, sizeof(toy.name))) {
      throw std::runtime_error(
          "Не удалось прочитать запись об игрушке из файла «" + file_name +
          "»: название повреждено. Проверьте файл.");
    }
    if (toy.min_age <= 4 && toy.max_age >= 5) {
      toy_names.emplace_back(toy.name);
    }
  }
  return toy_names;
}

void FileWork::FillTask4File(const std::string& file_name,
                             std::size_t value_count) {
  std::ofstream output = input::OpenTextOutput(file_name);
  std::mt19937 random_engine = CreateRandomEngine();
  std::uniform_int_distribution<int> distribution(-1000, 1000);
  for (std::size_t index = 0; index < value_count; ++index) {
    output << distribution(random_engine) << '\n';
  }
  input::CheckOutput(output, file_name);
}

double FileWork::CalculateAverage(const std::string& file_name) {
  std::ifstream input_file = input::OpenTextInput(file_name);
  long double sum = 0.0;
  std::size_t value_count = 0;
  long long value = 0;
  while (input::ReadInteger(input_file, value, file_name)) {
    sum += value;
    ++value_count;
  }
  if (value_count == 0) {
    throw std::runtime_error("В файле «" + file_name +
                             "» нет чисел для вычисления среднего.");
  }
  return static_cast<double>(sum / value_count);
}

void FileWork::FillTask5File(const std::string& file_name,
                             std::size_t value_count,
                             std::size_t values_per_line) {
  if (values_per_line == 0 && value_count != 0) {
    throw std::invalid_argument(
        "Укажите, сколько чисел записывать в одной строке. Значение должно "
        "быть больше нуля.");
  }

  std::ofstream output = input::OpenTextOutput(file_name);
  std::mt19937 random_engine = CreateRandomEngine();
  std::uniform_int_distribution<int> distribution(-20, 20);
  for (std::size_t index = 0; index < value_count; ++index) {
    if (index > 0) {
      output << (index % values_per_line == 0 ? '\n' : ' ');
    }
    output << distribution(random_engine);
  }
  if (value_count > 0) {
    output << '\n';
  }
  input::CheckOutput(output, file_name);
}

long long FileWork::MultiplyOddElements(const std::string& file_name) {
  std::ifstream input_file = input::OpenTextInput(file_name);
  long long product = 1;
  bool found_odd_value = false;
  long long value = 0;
  while (input::ReadInteger(input_file, value, file_name)) {
    if (value % 2 != 0) {
      const long long max_value = std::numeric_limits<long long>::max();
      const long long min_value = std::numeric_limits<long long>::min();
      const bool overflow =
          (product > 0 && value > 0 && product > max_value / value) ||
          (product > 0 && value < 0 && value < min_value / product) ||
          (product < 0 && value > 0 && product < min_value / value) ||
          (product < 0 && value < 0 && product < max_value / value);
      if (overflow) {
        throw std::overflow_error(
            "Произведение нечётных чисел слишком велико и не помещается "
            "в переменную.");
      }
      product *= value;
      found_odd_value = true;
    }
  }
  if (!found_odd_value) {
    return 1;
  }
  return product;
}

void FileWork::CopyLinesWithoutLetters(const std::string& input_file_name,
                                       const std::string& output_file_name) {
  input::EnsureDifferentFiles(input_file_name, output_file_name);
  std::ifstream input_file = input::OpenTextInput(input_file_name);
  std::ofstream output = input::OpenTextOutput(output_file_name);

  std::string line;
  while (std::getline(input_file, line)) {
    if (!input::ContainsLetter(line)) {
      output << line << '\n';
    }
  }
  if (!input_file.eof()) {
    throw std::runtime_error("Не удалось дочитать файл «" + input_file_name +
                             "». Проверьте, не повреждён ли файл.");
  }
  input::CheckOutput(output, output_file_name);
}