#include <iostream>
#include <iomanip>

double readValue();

short readOption();

bool isValid();

void cleanScreen();
void pauseScreen();

struct tank
{
	double liters;
	double salePrice;
	double priceCost;
};

struct gasStation
{
	tank gasoline = { 500, 5.80, 4.50 };
	tank etanol = { 500, 3.90, 2.80 };

	double cash = 0;

	bool restockTank(tank& tank, double liters)
	{
		if (liters <= 0)
		{
			std::cout << "Quantidade invalida\n\n";
			pauseScreen();
			return false;
		}

		double totalCost = liters * tank.priceCost;

		if (totalCost <= cash)
		{
			cash -= liters * tank.priceCost;
			tank.liters += liters;
			return true;
		}
		else
		{
			std::cout << "O total e " << totalCost << " o caixa so tem " << cash << ". Valor insufiente.\n\n";
			pauseScreen();
			return false;
		}
	}

	bool sellByLiters(tank& tank, double liters)
	{
		if (liters <= 0)
		{
			std::cout << "Valor ou quantidade invalida!\n\n";
			pauseScreen();
			return false;
		}

		if (liters <= tank.liters)
		{
			tank.liters -= liters;
			cash += liters * tank.salePrice;
			return true;
		}
		else
		{
			std::cout << "O tanque nao tem litros o suficiente.\n\n";
			pauseScreen();
			return false;
		}
	}

	void processSales(tank& tank, short chooseSaleMode)
	{
		if (chooseSaleMode == 1)
		{
			sellByAmount(tank, readValue());
		}
		else if (chooseSaleMode == 2)
		{
			sellByLiters(tank, readValue());
		}
		else
		{
			restockTank(tank, readValue());
		}
	}

	bool sellByAmount(tank& tank, double value)
	{
		return sellByLiters(tank, value / tank.salePrice);
	}

	bool handleFuel(short chooseSaleMode)
	{
		switch (readOption())
		{
		case 1:
			processSales(gasoline, chooseSaleMode);
			cleanScreen();
			return false;
		case 2:
			processSales(etanol, chooseSaleMode);
			cleanScreen();
			return false;
		case 3:
			cleanScreen();
			return false;
		default:
			std::cout << "Digite uma opcao valida!\n\n";
			return true;
		}
	}

	void chooseFuel(short chooseSaleMode)
	{
		cleanScreen();
		do
		{
			std::cout << "Escolha o combustivel\n\n";
			std::cout << "1. Gasolina\n";
			std::cout << "2. Etanol\n";
			std::cout << "3. Voltar\n\n";
			std::cout << "Escolha: ";
		} while (handleFuel(chooseSaleMode));
	}

	void showStatus()
	{
		cleanScreen();
		std::cout << "O caixa tem " << cash << " reais.\n\n";
		std::cout << "O tanque de Gasolina tem " << gasoline.liters << " litros\n";
		std::cout << "O tanque de Etanol tem " << etanol.liters << " litros\n\n\n";
	}
};

bool handleMainMenu(gasStation& station);

void cleanScreen()
{
	std::cout << "\033[2J\033[3J\033[H";
}

void pauseScreen()
{
	std::cout << "Pressione ENTER para continuar...";
	std::cin.get();
}

int main()
{
	gasStation station;

	std::cout << std::fixed << std::setprecision(2);

	do
	{
		std::cout << "1. Abastecer por Valor\n";
		std::cout << "2. Abastecer por Litros\n";
		std::cout << "3. Ver Nivel dos Tanques e Caixa\n";
		std::cout << "4. Reabastecer Tanques\n";
		std::cout << "5. Sair\n";

		std::cout << "Digite uma opcao: ";
	} while (handleMainMenu(station));

	return 0;
}

short readOption()
{
	short option;
	std::cin >> option;

	if (isValid())
		return option;

	return -1;
}

bool isValid()
{
	if (std::cin.fail())
	{
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		return false;
	}

	std::cin.ignore(10000, '\n');
	return true;
}

bool handleMainMenu(gasStation& station)
{
	switch (readOption())
	{
	case 1:
		station.chooseFuel(1);
		return true;
	case 2:
		station.chooseFuel(2);
		return true;
	case 3:
		station.showStatus();
		return true;
	case 4:
		station.chooseFuel(3);
		return true;
	case 5:
		return false;
	default:
		std::cout << "Digite uma opcao valida!\n\n";
		return true;
	}
}

double readValue()
{
	double value;
	std::cout << "Digite o valor: ";
	std::cin >> value;

	if (isValid())
		return value;

	return -1.0;
}