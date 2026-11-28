/**********************************************
* Автор: Горбунова Настя                      *
* Вариант: 5                                  *
* Задание: Исключения, тестирование и отладка *
**********************************************/

#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

int parseInteger(const string& text) {
  size_t used = 0;
  int value = stoi(text, &used);
  if (used != text.size()) {
	throw invalid_argument("После числа есть лишние символы");
  }
  return value;
}

double calculatePrice(int hours) {
  if (hours < 1 || hours > 72) {
	throw out_of_range("Срок от 1 до 72 часов");
  }
  if (hours <= 24) {
	return hours * 20.0;
  }
  return (24 * 20.0) + ((hours - 24) * 10.0);
}

int main() {
  try {
	string hoursText;
	cout << "Enter hours: ";
	if (!getline(cin, hoursText)) {
	  throw runtime_error("Ошибка чтения");
	}

	int hours = parseInteger(hoursText);
	double totalPrice = calculatePrice(hours);

	cout << "Total price: " << totalPrice << "rub.\n";

  } catch (const invalid_argument& error) {
	  cerr << "Неверная запись числа: " << error.what() << '\n';
	  return 1;
  } catch (const out_of_range& error) {
	  cerr << "Недопустимое значение: " << error.what() << '\n';
	  return 1;
  } catch (const exception& error) {
	  cerr << "Не удалось выполнить операцию: " << error.what() << '\n';
	  return 1;
  }

  return 0;
}