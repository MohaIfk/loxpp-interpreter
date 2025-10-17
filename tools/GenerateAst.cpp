#include <iostream>
#include <vector>
#include <filesystem>
#include <fstream>

std::string trim(const std::string_view sv) {
  size_t start = 0, end = sv.size();
  while (start < end && std::isspace(static_cast<unsigned char>(sv[start]))) ++start;
  while (end > start && std::isspace(static_cast<unsigned char>(sv[end - 1]))) --end;
  return std::string(sv.substr(start, end - start));
}

std::vector<std::string> split(const std::string_view sv, const std::string_view delim) {
  std::vector<std::string> result;
  size_t start = 0, end;

  while ((end = sv.find(delim, start)) != std::string_view::npos) {
    result.emplace_back(sv.substr(start, end - start));
    start = end + delim.size();
  }

  result.emplace_back(sv.substr(start));
  return result;
}

void defineType(std::ofstream& outputFile, const std::string& baseName, const std::string& className, const std::string& fieldList, const std::string &visitor_ret = "Object") {
  auto fields = split(fieldList, ", ");

  outputFile << "struct " << className << " : " << baseName << " {" << std::endl;
  for (const auto& field : fields) {
    outputFile << "  " << field << ";" << std::endl;
  }
  outputFile << "\n";
  outputFile << "  explicit " << className << "(" << fieldList << ") :";
  int i = 0;
  for (const auto& field : fields) {
    bool is_uptr = split(field, " ")[0].starts_with("std::unique_ptr");
    std::string fieldName = split(field, " ")[1];
    outputFile << " " << fieldName << "(" << (is_uptr? "std::move(" : "") << fieldName << (is_uptr? ")" : "") << ")" << (++i != fields.size() ? ", " : " ");
  }
  outputFile << " {}" << "\n\n";
  outputFile << "  " << visitor_ret << " accept(" << baseName << "Visitor& visitor) const override {\n";
  outputFile << "    return visitor.visit" << className << "(*this);\n";
  outputFile << "  }\n";
  outputFile << "};\n" << std::endl;
}

void defineAst(const std::string& outputDir, const std::string& baseName, std::vector<std::string> types, std::vector<std::string> includes = {}, const std::string &visitor_ret = "Object") {
  std::filesystem::path outputDirPath = outputDir;
  outputDirPath /= baseName + ".hpp";

  auto baseName_lower = baseName;
  std::ranges::transform(baseName_lower, baseName_lower.begin(), ::tolower);

  std::ofstream outputFile(outputDirPath, std::ios::out);
  outputFile << "#pragma once\n#include \"types.hpp\"\n#include \"Token.h\"\n" << std::endl;
  for (const auto& incl : includes) {
    outputFile << "#include " << incl << "\n" << std::endl;
  }
  outputFile << "\n";
  outputFile << "namespace " << baseName << " {\n";
  outputFile << "\n";
  outputFile << "// Forward declarations\n";
  for (auto type : types) {
    auto typeName = trim(split(type, "!")[0]);
    outputFile << "struct " << typeName << ";" << std::endl;
  }
  outputFile << "\n";
  outputFile << "struct " << baseName << "Visitor {\n";
  for (auto type : types) {
    auto typeName = trim(split(type, "!")[0]);
    outputFile << "  virtual " << visitor_ret << " visit" << typeName << "(const " << typeName << "& " << baseName_lower << ") = 0;\n";
  }
  outputFile << "  virtual ~" << baseName << "Visitor() = default;\n";
  outputFile << "};\n";
  outputFile << "\n";
  outputFile << "struct " << baseName << " {\n";
  outputFile << "  virtual ~" << baseName << "() = default;\n\n";
  outputFile << "  virtual " << visitor_ret << " accept(" << baseName << "Visitor& visitor) const = 0;\n};\n\n";

  for (auto type : types) {
    auto p = split(type, "!");
    std::string typeName = trim(p[0]);
    std::string fields = trim(p[1]);
    defineType(outputFile, baseName, typeName, fields, visitor_ret);
  }
  outputFile << "};\n";
  outputFile.flush();
  outputFile.close();
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Usage: generate_ast <output directory>";
    return 64;
  }

  std::string outputDir = argv[1];

  defineAst(outputDir, "Expr", {
    "Assign   ! Token name, std::unique_ptr<Expr> value",
    "Binary   ! std::unique_ptr<Expr> left, Token _operator, std::unique_ptr<Expr> right",
    "Call     ! std::unique_ptr<Expr> callee, Token paren, std::unique_ptr<std::vector<std::unique_ptr<Expr>>> arguments",
    "Get      ! std::unique_ptr<Expr> object, Token name",
    "Grouping ! std::unique_ptr<Expr> expression",
    "Literal  ! ObjPtr value",
    "Logical  ! std::unique_ptr<Expr> left, Token _operator, std::unique_ptr<Expr> right",
    "Set      ! std::unique_ptr<Expr> object, Token name, std::unique_ptr<Expr> value",
    "Super    ! Token keyword, Token method",
    "This     ! Token keyword",
    "Unary    ! Token _operator, std::unique_ptr<Expr> right",
    "Variable ! Token name"
  }, {}, "ObjPtr");

  defineAst(outputDir, "Stmt", {
    "Block      ! std::unique_ptr<std::vector<std::unique_ptr<Stmt>>> statements",
    "Function   ! Token name, std::vector<Token> params, std::unique_ptr<std::vector<std::unique_ptr<Stmt>>> body, bool is_static",
    "Class      ! Token name, std::unique_ptr<Expr::Variable> superclass, std::unique_ptr<std::vector<std::unique_ptr<Function>>> methods",
    "Expression ! std::unique_ptr<Expr::Expr> expression",
    "If         ! std::unique_ptr<Expr::Expr> condition, std::unique_ptr<Stmt> thenBranch, std::unique_ptr<Stmt> elseBranch",
    "Print      ! std::unique_ptr<Expr::Expr> expression",
    "Return     ! Token keyword, std::unique_ptr<Expr::Expr> value",
    "Var        ! Token name, std::unique_ptr<Expr::Expr> initializer",
    "While      ! std::unique_ptr<Expr::Expr> condition, std::unique_ptr<Stmt> body"
  }, {}, "void");
}
