#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe {
public:
	std::string potionName;
	std::vector<std::string> ingredients; // 단일 재료에서 재료 '목록'으로 변경

	// 생성자: 재료 목록을 받아 초기화하도록 수정
	PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
		: potionName(name), ingredients(ingredients) {
	}
};

class RecipeManager {
private:
	std::vector<PotionRecipe> recipes;
public:
	void AddRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
		recipes.push_back(PotionRecipe(name, ingredients));
		std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
	}

	PotionRecipe FindRecipeByName(const std::string& name) const
	{
		for (const auto& recipe : recipes) {
			if (recipe.potionName == name) {
				return recipe;
			}
		}
		return PotionRecipe("", {}); // 빈 레시피 반환
	}

	std::vector<PotionRecipe> FindRecipeByIngredient(const std::string& ingredient) const {
		std::vector<PotionRecipe> foundRecipes;
		for (const auto& r : recipes)
		{
			if (std::find(r.ingredients.begin(), r.ingredients.end(), ingredient) != r.ingredients.end())
			{
				foundRecipes.push_back(r);
			}
		}

		return foundRecipes;

	}

	const std::vector<PotionRecipe>& GetAllRecipes() const {
		return recipes;
	}


};

class StockManager {
private:
	std::map<std::string, int> potionStock;
public:
	static const int Max_Stock = 3;
	void InitializeStock(const std::string& potionName) {
		if (!potionStock.count(potionName)) potionStock[potionName] = Max_Stock;
	}

	bool dispensePotion(const std::string& potionName)
	{
		auto it = potionStock.find(potionName);
		if (it == potionStock.end()) return false;
		if (it->second <= 0) return false;

		it->second--;
		return true;

	}

	void returnPotion(const std::string& potionName)
	{
		auto it = potionStock.find(potionName);
		if (it == potionStock.end()) return;
		if (it->second < Max_Stock) it->second++;
	}

	int getStock(const std::string& potionName) const
	{
		auto it = potionStock.find(potionName);
		if (it == potionStock.end()) return 0;
		return it->second;
	}
};

// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop {
private:
	RecipeManager manager;
	StockManager stock;

public:

	// addRecipe 메서드: 재료 목록(vector)을 매개변수로 받도록 수정
	void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
		manager.AddRecipe(name, ingredients);
		stock.InitializeStock(name);
		std::cout << ">> 물약 '" << name << "'의 재고가 초기화되었습니다. (최대 " << StockManager::Max_Stock << "개)\n";

	}

	// 모든 레시피 출력 메서드
	void displayAllRecipes() const {
		const auto& all = manager.GetAllRecipes();
		if (all.empty()) {
			std::cout << "아직 등록된 레시피가 없습니다.\n";
			return;
		}
		std::cout << "\n--- [ 전체 레시피 목록 ] ---\n";
		for (const auto& r : all) {
			std::cout << "- 물약 이름: " << r.potionName << "\n  > 필요 재료: ";
			for (size_t i = 0; i < r.ingredients.size(); ++i) {
				std::cout << r.ingredients[i];
				if (i + 1 < r.ingredients.size()) std::cout << ", ";
			}
			std::cout << "\n";
		}
		std::cout << "---------------------------\n";
	}

	PotionRecipe searchRecipeByName(const std::string& name) const {
		return manager.FindRecipeByName(name);
	}

	std::vector<PotionRecipe> searchRecipeByIngredient(const std::string& ingredient) const {
		return manager.FindRecipeByIngredient(ingredient);
	}

	int getStock(const std::string& potionName) const {
		return stock.getStock(potionName);
	}

	bool dispensePotion(const std::string& potionName) {
		return stock.dispensePotion(potionName);
	}

	bool returnBottle(const std::string& potionName) {
		int before = stock.getStock(potionName);
		stock.returnPotion(potionName);
		int after = stock.getStock(potionName);
		return after > before;
	}

	void displayAllStocks() const {
		const auto& all = manager.GetAllRecipes();
		std::cout << "\n--- [ 전체 재고 현황 ] ---\n";
		if (all.empty()) std::cout << "(등록된 레시피가 없습니다)\n";
		for (const auto& r : all)
			std::cout << "- " << r.potionName << " : " << stock.getStock(r.potionName)
			<< "/" << StockManager::Max_Stock << "\n";
		std::cout << "--------------------------\n";
	}
};




int main() {
	AlchemyWorkshop myWorkshop;

	while (true) {
		std::cout << " 연금술 공방 관리 시스템" << std::endl;
		std::cout << "1. 레시피 추가" << std::endl;
		std::cout << "2. 모든 레시피 출력" << std::endl;
		std::cout << "3. [검색] 물약 이름으로" << std::endl;
		std::cout << "4. [검색] 재료 이름으로" << std::endl;
		std::cout << "5. 재고 전체 보기" << std::endl;
		std::cout << "6. 물약 지급 (이름)" << std::endl;
		std::cout << "7. 공병 반환 (이름)" << std::endl;
		std::cout << "8. 종료" << std::endl;
		std::cout << "선택: ";

		int choice;
		std::cin >> choice;

		if (std::cin.fail()) {
			std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			continue;
		}

		if (choice == 1) {
			std::string name;
			std::cout << "물약 이름: ";
			std::cin.ignore(10000, '\n');
			std::getline(std::cin, name);

			// 여러 재료를 입력받기 위한 로직
			std::vector<std::string> ingredients_input;
			std::string ingredient;
			std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;

			while (true) {
				std::cout << "재료 입력: ";
				std::getline(std::cin, ingredient);

				// 사용자가 '끝'을 입력하면 재료 입력 종료
				if (ingredient == "끝") {
					break;
				}
				ingredients_input.push_back(ingredient);
			}

			// 입력받은 재료가 하나 이상 있을 때만 레시피 추가
			if (!ingredients_input.empty()) {
				myWorkshop.addRecipe(name, ingredients_input);
			}
			else {
				std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
			}

		}
		else if (choice == 2) {
			myWorkshop.displayAllRecipes();

		}
		else if (choice == 3) {
			std::cout << "검색할 물약 이름: ";
			std::string name;
			std::cin.ignore(10000, '\n');
			std::getline(std::cin, name);

			PotionRecipe r = myWorkshop.searchRecipeByName(name);
			if (r.potionName.empty()) {
				std::cout << ">> 해당 이름의 물약이 없습니다.\n";
			}
			else {
				std::cout << "\n[검색 결과]\n- 물약 이름: " << r.potionName << "\n  > 필요 재료: ";
				for (size_t i = 0; i < r.ingredients.size(); ++i) {
					std::cout << r.ingredients[i];
					if (i + 1 < r.ingredients.size()) std::cout << ", ";
				}

				std::cout << "\n  > 현재 재고: " << myWorkshop.getStock(r.potionName)
					<< "/" << StockManager::Max_Stock << "\n";
			}

		}
		else if (choice == 4) {
			std::cout << "검색할 재료 이름: ";
			std::string name;
			std::cin.ignore(10000, '\n');
			std::getline(std::cin, name);
			auto list = myWorkshop.searchRecipeByIngredient(name);
			if (list.empty()) std::cout << ">> 해당 재료를 포함하는 레시피가 없습니다.\n";
			else {
				std::cout << "\n[검색 결과: '" << name << "' 포함 레시피]\n";
				for (size_t i = 0; i < list.size(); ++i) {
					std::cout << i + 1 << ") " << list[i].potionName << "\n   > 재료: ";
					for (size_t j = 0; j < list[i].ingredients.size(); ++j) {
						std::cout << list[i].ingredients[j];
						if (j + 1 < list[i].ingredients.size()) std::cout << ", ";
					}
					std::cout << "\n   > 재고: " << myWorkshop.getStock(list[i].potionName)
						<< "/" << StockManager::Max_Stock << "\n";
				}
			}

		}
		else if (choice == 5) {
			myWorkshop.displayAllStocks();
		}
		else if (choice == 6) {
			std::cout << "지급할 물약 이름: ";
			std::string name;
			std::cin.ignore(10000, '\n');
			std::getline(std::cin, name);
			if (myWorkshop.dispensePotion(name))
				std::cout << ">> '" << name << "' 지급 완료! (남은 재고 "
				<< myWorkshop.getStock(name) << ")\n";
			else
				std::cout << ">> 재고 부족 또는 존재하지 않는 물약입니다.\n";

		}
		else if (choice == 7) {
			std::cout << "반환 처리할 물약 이름: ";
			std::string name;
			std::cin.ignore(10000, '\n');
			std::getline(std::cin, name);
			if (myWorkshop.returnBottle(name))
				std::cout << ">> '" << name << "' 공병 반환 완료! (현재 재고 "
				<< myWorkshop.getStock(name) << ")\n";
			else
				std::cout << ">> 반환 실패: 존재하지 않거나 이미 최대 재고입니다.\n";
		}
		else if (choice == 8) {
			std::cout << "공방 문을 닫습니다..." << std::endl;
			break;

		}
		else {
			std::cout << "잘못된 선택입니다. 다시 시도하세요." << std::endl;
		}
	}

	return 0;
}