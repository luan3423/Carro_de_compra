CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = carrinho
OBJS = main.o Carrinho.o CarrinhoComum.o CarrinhoPremium.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.o: main.cpp Carrinho.hpp CarrinhoComum.hpp CarrinhoPremium.hpp IDesconto.hpp IOperacoesCarrinho.hpp
Carrinho.o: Carrinho.cpp Carrinho.hpp IOperacoesCarrinho.hpp
CarrinhoComum.o: CarrinhoComum.cpp CarrinhoComum.hpp Carrinho.hpp
CarrinhoPremium.o: CarrinhoPremium.cpp CarrinhoPremium.hpp Carrinho.hpp IDesconto.hpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
