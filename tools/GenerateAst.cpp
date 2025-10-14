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

void defineType(std::ofstream& outputFile_cpp, const std::string& baseName, const std::string& className, const std::string& fieldList) {
  auto fields = split(fieldList, ", ");

  outputFile_cpp << "struct " << className << " : " << baseName << " {" << std::endl;
  for (const auto& field : fields) {
    outputFile_cpp << "  " << field << ";" << std::endl;
  }
  outputFile_cpp << "\n";
  outputFile_cpp << "  explicit " << className << "(" << fieldList << ") :";
  int i = 0;
  for (const auto& field : fields) {
    std::string fieldName = split(field, " ")[1];
    outputFile_cpp << " " << fieldName << "(" << fieldName << ")" << (++i != fields.size() ? ", " : " ");
  }
  outputFile_cpp << " {}" << "\n\n";
  outputFile_cpp << "  template<typename R>\n";
  outputFile_cpp << "  R accept(" << baseName << "Visitor<R>& visitor) const {\n";
  outputFile_cpp << "    return visitor.visit" << className << "(*this);\n";
  outputFile_cpp << "  }\n";
  outputFile_cpp << "};\n" << std::endl;
}

void defineAst(const std::string& outputDir, const std::string& baseName, std::vector<std::string> types) {
  std::filesystem::path outputDirPath_cpp = outputDir;
  auto outputDirPath_h = outputDirPath_cpp;
  outputDirPath_cpp /= baseName + ".cpp";
  outputDirPath_h /= baseName + ".h";

  auto baseName_lower = baseName;
  std::ranges::transform(baseName_lower, baseName_lower.begin(), ::tolower);

  std::ofstream outputFile_cpp(outputDirPath_cpp, std::ios::out);
  outputFile_cpp << "#include <vector>\n" << "#include \"Token.h\"\n" << std::endl;
  outputFile_cpp << "\n";
  outputFile_cpp << "// Forward declarations\n";
  for (auto type : types) {
    auto typeName = trim(split(type, "!")[0]);
    outputFile_cpp << "struct " << typeName << ";" << std::endl;
  }
  outputFile_cpp << "\n";
  outputFile_cpp << "template<typename R>\n";
  outputFile_cpp << "struct " << baseName << "Visitor {\n";
  for (auto type : types) {
    auto typeName = trim(split(type, "!")[0]);
    outputFile_cpp << "  virtual R visit" << typeName << "(const " << typeName << "& " << baseName_lower << ") = 0;\n";
  }
  outputFile_cpp << "  virtual ~" << baseName << "Visitor() = default;\n";
  outputFile_cpp << "};\n";
  outputFile_cpp << "\n";
  outputFile_cpp << "struct " << baseName << " {\n";
  outputFile_cpp << "  virtual ~" << baseName << "() = default;\n\n";
  outputFile_cpp << "  template<typename R>\n";
  outputFile_cpp << "  R accept(" << baseName << "Visitor<R>& visitor) const {\n";
  outputFile_cpp << "    throw std::runtime_error(\"accept() Not implemented\");\n  }\n";
  outputFile_cpp << "};\n\n";

  for (auto type : types) {
    auto p = split(type, "!");
    std::string typeName = trim(p[0]);
    std::string fields = trim(p[1]);
    defineType(outputFile_cpp, baseName, typeName, fields);
  }
  outputFile_cpp.flush();
  outputFile_cpp.close();
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Usage: generate_ast <output directory>";
    return 64;
  }

  std::string outputDir = argv[1];

  defineAst(outputDir, "Expr", {
    "Binary   ! std::unique_ptr<Expr> left, Token _operator, std::unique_ptr<Expr> right",
    "Grouping ! std::unique_ptr<Expr> expression",
    "Literal  ! Object value",
    "Unary    ! Token _operator, std::unique_ptr<Expr> right"
  });
}
