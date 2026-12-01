#ifndef LAB5_INPUT_H_
#define LAB5_INPUT_H_

#include <cstddef>
#include <fstream>
#include <istream>
#include <stdexcept>
#include <string>


namespace input {

std::ifstream OpenBinaryInput(const std::string& file_name);
std::ofstream OpenBinaryOutput(const std::string& file_name);
std::ifstream OpenTextInput(const std::string& file_name);
std::ofstream OpenTextOutput(const std::string& file_name);

template <typename T>
bool ReadBinaryRecord(std::istream& stream, T& value,
                      const std::string& file_name) {
  stream.read(reinterpret_cast<char*>(&value), sizeof(value));
  if (stream) {
    return true;
  }
  if (stream.eof() && !stream.bad() && stream.gcount() == 0) {
    return false;
  }
  throw std::runtime_error(
      "Не удалось прочитать данные из файла «" + file_name +
      "». Возможно, файл повреждён или содержит неполную запись.");
}

bool ReadInteger(std::istream& stream, long long& value,
                 const std::string& file_name);
bool ReadMenuChoice(int* choice);
bool ReadPositiveSize(const std::string& prompt, std::size_t* value);
bool ReadFileName(const std::string& prompt, std::string* file_name);
bool IsNullTerminated(const char* value, std::size_t size);
bool ContainsLetter(const std::string& line);
void EnsureDifferentFiles(const std::string& input_file_name,
                          const std::string& output_file_name);
void CheckOutput(const std::ostream& output, const std::string& file_name);

}  // namespace input

#endif  // LAB5_INPUT_H_
