#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>


using namespace std;

string toLowerCase(const string &str) { // приводим все к единому регистру
  string res = str;
  for (char &ch : res) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  return res;
}

void buildLast(const vector<string> &pattern, // строим хеш таблицу последних вхождений
               unordered_map<string, int> &last) {
  for (int i = 0; i < pattern.size(); i++) {
    last[pattern[i]] = i; // если слова нет, оно записывается. если есть - обновляется.
  }
} // badshift = i - lastposition

void buildSuffixes(const vector<string> &pattern, vector<int> &suff) { // вычисляем массив суфф для каждого индекса i
  int m = static_cast<int>(pattern.size());
  suff[m - 1] = m;
  int f = 0;
  int g = m - 1;
  for (int i = m - 2; i >= 0; i--) {
    if (i > g && suff[i + m - 1 - f] < i - g) {
      suff[i] = suff[i + m - 1 - f]; // если текущая позиция наход. внутри ранее исследов. участка, можно юзать уже вычисленное знач. суфф без повторного сравнения
    } else { // если готовый резульат юзать нельзя, алгоритм сам проверяет совпадение суффиксов
      if (i < g) {
        g = i;
      }
      f = i;
      while (g >= 0 && pattern[g] == pattern[g + m - 1 - f]) {
        g--;
      }
      suff[i] = f - g;
    }
  }
} // главная идея - заранее определить совпадающие окончания частей образца, чтобы потом заюзать эту инфу для расчета сдвигов

void buildGoodSuffix(const vector<string> &pattern, const vector<int> &suff, // строим таблицу хорошего суфф, которая определяет, наск. можно сдвинуть образец после несовпад.
                     vector<int> &goodSuffix) {
  int m = static_cast<int>(pattern.size());
  goodSuffix.assign(m, m);
  int j = 0;
  for (int i = m - 1; i >= 0; i--) {
    if (suff[i] == i + 1) { // суфффикс подстроки от начала образца до i совпадает с суфф всего образца (найдено совпад. префикса образца с его суффиксом)
      while (j < m - 1 - i) {
        if (goodSuffix[j] == m) {
          goodSuffix[j] = m - 1 - i;
        }
        j++;
      }
    }
  }
  for (int i = 0; i < m - 1; i++) {
    goodSuffix[m - 1 - suff[i]] = m - 1 - i;
  }
}

vector<string> splitWords(const string &str) { // разделить строку на отдельные слова+привести каждое к ниж.регистру, потому что алгоритм работает с послед.слов а не символами
  vector<string> words;
  string word;
  stringstream ss(str);
  while (ss >> word) {
    words.push_back(toLowerCase(word));
  }
  return words;
}

void apostolicoGiancarlo(const vector<string> &pattern,
                         const vector<string> &text,
                         const vector<pair<int, int>> &positions,
                         const unordered_map<string, int> &last,
                         const vector<int> &suff,
                         const vector<int> &goodSuffix) {
  int m = static_cast<int>(pattern.size());
  int n = static_cast<int>(text.size());

  if (m == 0 || n < m) {
    return;
  }

  vector<int> skip(m, 0);
  int s = 0;
  while (s <= n - m) {
    int i = m - 1;
    while (i >= 0) {
      int k = skip[(s + i) % m];
      int h = suff[i];
      if (k > 0) {
        if (k > h) {
          if (h == i + 1) {
            i = -1;
          } else {
            i -= h;
          }
          break;
        }
        i -= k;
        if (k < h) {
          break;
        }
      } else {
        if (pattern[i] == text[s + i]) {
          i--;
        } else {
          break;
        }
      }
    }
    int shift;
    if (i < 0) {
      cout << positions[s].first << ", " << positions[s].second << '\n';
      skip[(s + m - 1) % m] = m;
      shift = goodSuffix[0];
    } else {
      skip[(s + m - 1) % m] = m - 1 - i;
      auto it = last.find(text[s + i]);
      int lastPosition = -1;
      if (it != last.end()) {
        lastPosition = it->second;
      }
      int badShift = i - lastPosition;
      shift = max(goodSuffix[i], badShift);
    }
    for (int t = s; t < s + min(shift, m); t++) {
      skip[t % m] = 0;
    }
    s += shift;
  }
}

// получает образец и текст, юзает таблицы предвар.обработки, сравнивает слова справа налево, запоминает иныу о совпадениях, вычисляет величину сдвига и выводит координаты

int main() {
  string patternLine;
  getline(cin, patternLine);
  vector<string> pattern = splitWords(patternLine);
  int m = static_cast<int>(pattern.size());

  unordered_map<string, int> last;
  buildLast(pattern, last);

  vector<int> suff(m, 0);
  buildSuffixes(pattern, suff);

  vector<int> goodSuffix;
  buildGoodSuffix(pattern, suff, goodSuffix);

  vector<string> text;
  vector<pair<int, int>> positions;
  string line;
  int lineNumber = 0;
  while (getline(cin, line)) {
    lineNumber++;
    stringstream ss(line);
    string word;
    int wordNumber = 0;
    while (ss >> word) {
      wordNumber++;
      text.push_back(toLowerCase(word));
      positions.push_back({lineNumber, wordNumber});
    }
  }
  apostolicoGiancarlo(pattern, text, positions, last, suff, goodSuffix);
  return 0;
}