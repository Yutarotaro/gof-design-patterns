#include <memory>
#include <string>
#include <iostream>

struct Button   { virtual ~Button() = default;   virtual std::string render() const = 0; };
struct Checkbox { virtual ~Checkbox() = default; virtual std::string render() const = 0; };

struct MacButton   : Button   { std::string render() const override { return "( OK )"; } };
struct MacCheckbox : Checkbox { std::string render() const override { return "[x]";    } };
struct WinButton   : Button   { std::string render() const override { return "[ OK ]"; } };
struct WinCheckbox : Checkbox { std::string render() const override { return "(v)";    } };

struct GuiFactory {                       // 一族まるごとを作る役
    virtual ~GuiFactory() = default;
    virtual std::unique_ptr<Button>   button()   const = 0;
    virtual std::unique_ptr<Checkbox> checkbox() const = 0;
};

struct MacFactory : GuiFactory {
    std::unique_ptr<Button>   button()   const override { return std::make_unique<MacButton>(); }
    std::unique_ptr<Checkbox> checkbox() const override { return std::make_unique<MacCheckbox>(); }
};

struct WinFactory : GuiFactory {
    std::unique_ptr<Button>   button()   const override { return std::make_unique<WinButton>(); }
    std::unique_ptr<Checkbox> checkbox() const override { return std::make_unique<WinCheckbox>(); }
};

std::string buildForm(const GuiFactory& f) {
    return f.button()->render() + " " + f.checkbox()->render();
}

int main() {
    std::cout << buildForm(MacFactory()) << "\n";   // ( OK ) [x]
    std::cout << buildForm(WinFactory()) << "\n";   // [ OK ] (v)
}
