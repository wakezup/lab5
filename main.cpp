#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "filework.h"
#include "input.h"


namespace {

void PrintMenu() {
  std::cout << "\n=== Лабораторная работа: работа с файлами ===\n"
            << "Задания 1–5 создают или перезаписывают указанный файл.\n"
            << "1. Найти максимальный модуль среди элементов с нечётными "
               "номерами\n"
            << "2. Заполнить матрицу и найти нужный столбец\n"
            << "3. Найти игрушки для детей 4–5 лет\n"
            << "4. Вычислить среднее арифметическое\n"
            << "5. Перемножить нечётные числа\n"
            << "6. Скопировать строки без букв в другой файл\n"
            << "0. Выход\n";
}

bool RunTask1() {
  std::string file_name;
  std::size_t value_count = 0;
  if (!input::ReadFileName("Введите имя бинарного файла: ", &file_name) ||
      !input::ReadPositiveSize("Сколько случайных чисел записать в файл? ",
                               &value_count)) {
    return false;
  }

  FileWork::FillTask1File(file_name, value_count);
  const double result = FileWork::FindMaxAbsOddIndexed(file_name);
  std::cout << "Максимальный модуль среди элементов с нечётными номерами: "
            << result << "\nДанные сохранены в файле «" << file_name
            << "».\n";
  return true;
}

bool RunTask2() {
  std::string file_name;
  std::size_t value_count = 0;
  std::size_t matrix_size = 0;
  if (!input::ReadFileName("Введите имя бинарного файла: ", &file_name) ||
      !input::ReadPositiveSize("Сколько случайных чисел записать в файл? ",
                               &value_count) ||
      !input::ReadPositiveSize("Введите размер квадратной матрицы n: ",
                               &matrix_size)) {
    return false;
  }

  FileWork::FillTask2File(file_name, value_count);
  std::vector<int> values;
  const int column =
      FileWork::CopyToArrayAndFindColumn(file_name, matrix_size, values);

  if (matrix_size <= 10) {
    std::cout << "Полученная матрица:\n";
    for (std::size_t row = 0; row < matrix_size; ++row) {
      for (std::size_t column_index = 0; column_index < matrix_size;
          ++column_index) {
        std::cout << values[row * matrix_size + column_index] << '\t';
      }
      std::cout << '\n';
    }
  }
  std::cout << "Столбец с наибольшим количеством подходящих элементов: "
            << column << ".\nДанные сохранены в файле «" << file_name
            << "».\n";
  return true;
}

bool RunTask3() {
  std::string file_name;
  std::size_t toy_count = 0;
  if (!input::ReadFileName("Введите имя бинарного файла: ", &file_name) ||
      !input::ReadPositiveSize("Сколько случайных игрушек создать? ",
                               &toy_count)) {
    return false;
  }

  FileWork::FillTask3File(file_name, toy_count);
  const std::vector<std::string> toy_names =
      FileWork::FindToysForAgesFourToFive(file_name);
  if (toy_names.empty()) {
    std::cout << "В созданном файле не нашлось игрушек для детей 4–5 лет.\n";
  } else {
    std::cout << "Игрушки для детей 4–5 лет:\n";
    for (const std::string& toy_name : toy_names) {
      std::cout << "- " << toy_name << '\n';
    }
  }
  std::cout << "Данные сохранены в файле «" << file_name << "».\n";
  return true;
}

bool RunTask4() {
  std::string file_name;
  std::size_t value_count = 0;
  if (!input::ReadFileName("Введите имя текстового файла: ", &file_name) ||
      !input::ReadPositiveSize("Сколько случайных чисел записать в файл? ",
                               &value_count)) {
    return false;
  }

  FileWork::FillTask4File(file_name, value_count);
  std::cout << "Среднее арифметическое: "
            << FileWork::CalculateAverage(file_name)
            << "\nДанные сохранены в файле «" << file_name << "».\n";
  return true;
}

bool RunTask5() {
  std::string file_name;
  std::size_t value_count = 0;
  std::size_t values_per_line = 0;
  if (!input::ReadFileName("Введите имя текстового файла: ", &file_name) ||
      !input::ReadPositiveSize("Сколько случайных чисел записать в файл? ",
                               &value_count) ||
      !input::ReadPositiveSize("Сколько чисел записывать в одной строке? ",
                               &values_per_line)) {
    return false;
  }

  FileWork::FillTask5File(file_name, value_count, values_per_line);
  std::cout << "Произведение нечётных чисел: "
            << FileWork::MultiplyOddElements(file_name)
            << "\nДанные сохранены в файле «" << file_name << "».\n";
  return true;
}

bool RunTask6() {
  std::string input_file_name;
  std::string output_file_name;
  if (!input::ReadFileName("Введите имя исходного текстового файла: ",
                           &input_file_name) ||
      !input::ReadFileName(
          "Введите имя файла для результата (он будет перезаписан): ",
          &output_file_name)) {
    return false;
  }

  FileWork::CopyLinesWithoutLetters(input_file_name, output_file_name);
  std::cout << "Готово! Строки без букв сохранены в файле «"
            << output_file_name << "».\n";
  return true;
}

bool RunTask(int choice) {
  switch (choice) {
    case 1:
      return RunTask1();
    case 2:
      return RunTask2();
    case 3:
      return RunTask3();
    case 4:
      return RunTask4();
    case 5:
      return RunTask5();
    case 6:
      return RunTask6();
    default:
      return true;
  }
}

}  // namespace

int main() {
  while (true) {
    PrintMenu();
    int choice = 0;
    input::ReadMenuChoice(&choice);
    if (choice == 0) {
      std::cout << "До свидания!\n";
      return 0;
    }

    try {
      RunTask(choice);
    } catch (const std::exception& error) {
      std::cout << "\nНе удалось выполнить задание.\nПричина: "
                << error.what() << '\n';
    }
  }
}
