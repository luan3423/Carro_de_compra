#ifndef IDESCONTO_HPP
#define IDESCONTO_HPP

// Interface: capacidade de aplicar desconto.
class IDesconto {
public:
    virtual ~IDesconto() = default;

    virtual void aplicarDesconto() = 0;
};

#endif
