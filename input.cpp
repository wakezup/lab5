#include "input.h"

#include <cctype>
#include <filesystem>
#include <iostream>
#include <limits>


namespace input {

bool ReadMenuChoice(int* choice) {
  while (true) {
    std::cout << "\nВыберите задание (0–6): ";
    if (std::cin >> *choice) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      if (*choice >= 0 && *choice <= 6) {
        return true;
      }
      std::cout << "Пожалуйста, введите число от 0 до 6.\n";
      continue;
    }

    if (std::cin.eof()) {
      return false;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Не получилось прочитать выбор. Введите число от 0 до 6.\n";
  }
}

bool ReadPositiveSize(const std::string& prompt, std::size_t* value) {
  while (true) {
    std::cout << prompt;
    long long entered_value = 0;
    if (std::cin >> entered_value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      if (entered_value > 0 &&
          static_cast<unsigned long long>(entered_value) <=
              std::numeric_limits<std::size_t>::max()) {
        *value = static_cast<std::size_t>(entered_value);
        return true;
      }
      std::cout << "Введите целое число больше нуля.\n";
      continue;
    }

    if (std::cin.eof()) {
      return false;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Не получилось прочитать число. Попробуйте ещё раз.\n";
  }
}

bool ReadFileName(const std::string& prompt, std::string* file_name) {
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, *file_name)) {
      return false;
    }
    if (!file_name->empty()) {
      return true;
    }
    std::cout << "Имя файла не должно быть пустым.\n";
  }
}

std::ifstream OpenBinaryInput(const std::string& file_name) {
  std::ifstream input_file(file_name, std::ios::binary);
  if (!input_file) {
    throw std::runtime_error(
        "Не удалось открыть файл «" + file_name +
        "» для чтения. Проверьте путь к файлу.");
  }
  return input_file;
}

std::ofstream OpenBinaryOutput(const std::string& file_name) {
  std::ofstream output_file(file_name, std::ios::binary | std::ios::trunc);
  if (!output_file) {
    throw std::runtime_error(
        "Не удалось создать файл «" + file_name +
        "». Проверьте путь и права доступа.");
  }
  return output_file;
}

std::ifstream OpenTextInput(const std::string& file_name) {
  std::ifstream input_file(file_name);
  if (!input_file) {
    throw std::runtime_error(
        "Не удалось открыть файл «" + file_name +
        "» для чтения. Проверьте путь к файлу.");
  }
  return input_file;
}

std::ofstream OpenTextOutput(const std::string& file_name) {
  std::ofstream output_file(file_name, std::ios::trunc);
  if (!output_file) {
    throw std::runtime_error(
        "Не удалось создать файл «" + file_name +
        "». Проверьте путь и права доступа.");
  }
  return output_file;
}

bool ReadInteger(std::istream& stream, long long& value,
                 const std::string& file_name) {
  stream >> std::ws;
  if (stream.eof()) {
    return false;
  }
  if (!(stream >> value)) {
    throw std::runtime_error(
        "В файле «" + file_name +
        "» обнаружены данные, которые не являются целым числом. "
        "Проверьте содержимое файла.");
  }
  return true;
}

bool IsNullTerminated(const char* value, std::size_t size) {
  for (std::size_t index = 0; index < size; ++index) {
    if (value[index] == '\0') {
      return true;
    }
  }
  return false;
}

bool ContainsLetter(const std::string& line) {
  for (std::size_t index = 0; index < line.size(); ++index) {
    const unsigned char first_byte =
        static_cast<unsigned char>(line[index]);
    if (std::isalpha(first_byte) != 0) {
      return true;
    }

    if ((first_byte == 0xD0 || first_byte == 0xD1) &&
        index + 1 < line.size()) {
      const unsigned char next_byte =
          static_cast<unsigned char>(line[index + 1]);
      if ((next_byte & 0xC0) == 0x80) {
        return true;
      }
    }
  }
  return false;
}

void EnsureDifferentFiles(const std::string& input_file_name,
                          const std::string& output_file_name) {
  const std::filesystem::path input_path(input_file_name);
  const std::filesystem::path output_path(output_file_name);
  std::error_code error;
  if (input_path == output_path ||
      std::filesystem::equivalent(input_path, output_path, error)) {
    throw std::invalid_argument(
        "Укажите разные файлы для чтения и записи: иначе исходные данные "
        "будут потеряны.");
  }
}

void CheckOutput(const std::ostream& output, const std::string& file_name) {
  if (!output) {
    throw std::runtime_error(
        "Не удалось записать данные в файл «" + file_name +
        "». Проверьте свободное место и права доступа.");
  }
}

}  // namespace input
