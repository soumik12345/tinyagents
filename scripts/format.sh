#!/bin/bash

# Format and lint script for tinyagents project
# Usage: ./format.sh [format|lint|check|all]

set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SOURCE_DIRS=("src")

format_code() {
    echo "🎨 Formatting code with clang-format..."
    find "${SOURCE_DIRS[@]}" -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.hpp" \) \
        -exec clang-format -i {} \;
    echo "✅ Formatting complete!"
}

check_format() {
    echo "🔍 Checking code formatting..."
    local files_need_formatting=0
    while IFS= read -r -d '' file; do
        if ! clang-format --dry-run --Werror "$file" 2>/dev/null; then
            echo "❌ File needs formatting: $file"
            files_need_formatting=1
        fi
    done < <(find "${SOURCE_DIRS[@]}" -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.hpp" \) -print0)
    
    if [ $files_need_formatting -eq 0 ]; then
        echo "✅ All files are properly formatted!"
        return 0
    else
        echo "❌ Some files need formatting. Run './format.sh format' to fix."
        return 1
    fi
}

lint_code() {
    echo "🔎 Running clang-tidy..."
    
    # Try to find clang-tidy in common locations
    CLANG_TIDY=""
    if command -v clang-tidy &> /dev/null; then
        CLANG_TIDY="clang-tidy"
    elif [ -f "/opt/homebrew/opt/llvm/bin/clang-tidy" ]; then
        CLANG_TIDY="/opt/homebrew/opt/llvm/bin/clang-tidy"
    elif [ -f "/usr/local/opt/llvm/bin/clang-tidy" ]; then
        CLANG_TIDY="/usr/local/opt/llvm/bin/clang-tidy"
    else
        echo "⚠️  clang-tidy not found. Skipping linting."
        echo "💡 Install with: brew install llvm"
        echo "💡 Or add to PATH: export PATH=\"/opt/homebrew/opt/llvm/bin:\$PATH\""
        return 0
    fi
    
    # Generate compile_commands.json if it doesn't exist
    if [ ! -f "build/compile_commands.json" ]; then
        echo "📦 Generating compile_commands.json..."
        mkdir -p build
        cd build
        cmake .. -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
        cd ..
    fi
    
    find "${SOURCE_DIRS[@]}" -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.hpp" \) \
        -exec "$CLANG_TIDY" -p build {} \;
    echo "✅ Linting complete!"
}

case "${1:-all}" in
    format)
        format_code
        ;;
    lint)
        lint_code
        ;;
    check)
        check_format
        ;;
    all)
        format_code
        lint_code
        ;;
    *)
        echo "Usage: $0 [format|lint|check|all]"
        echo "  format - Format all source files with clang-format"
        echo "  lint   - Run clang-tidy on all source files"
        echo "  check  - Check if files are properly formatted (CI-friendly)"
        echo "  all    - Run both format and lint (default)"
        exit 1
        ;;
esac
