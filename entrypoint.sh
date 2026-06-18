#!/bin/bash
set -e

run_tests() {
    echo "======================================"
    echo "    Unit Tests: Encryptor (Catch2)"
    echo "======================================"
    /app/tests/test_encryptor
    echo ""

    echo "======================================"
    echo "    Unit Tests: FileManager (Catch2)"
    echo "======================================"
    /app/tests/test_filemanager
    echo ""

    echo "======================================"
    echo "    Scenario 1: Round-Trip"
    echo "======================================"
    /app/tests/scenario1
    echo ""

    echo "======================================"
    echo "    Scenario 2: Error Handling"
    echo "======================================"
    /app/tests/scenario2
    echo ""

    echo "======================================"
    echo "    ALL TESTS PASSED"
    echo "======================================"
}

run_app() {
    echo "Starting File Encryptor GUI..."
    /app/file_encryptor "$@"
}

case "${1}" in
    tests) run_tests ;;
    app)   shift; run_app "$@" ;;
    all)   run_tests; echo ""; run_app ;;
    *)
        echo "Usage: docker run [options] file-encryptor [tests|app|all]"
        echo ""
        echo "  tests  — run all unit tests and scenarios"
        echo "  app    — launch the GUI application"
        echo "  all    — run tests then launch app"
        exit 1
        ;;
esac
