file(STRINGS "${AGP_VERSION_HEADER}" version_line REGEX "^#define AUTOGITPULL_VERSION_STR ")
if(NOT version_line MATCHES "^#define AUTOGITPULL_VERSION_STR \"([0-9]+\\.[0-9]+\\.[0-9]+)\"$")
  message(FATAL_ERROR "Could not read stable version from header")
endif()
set(expected "${CMAKE_MATCH_1}")
set(tag "$ENV{AUTOGITPULL_EXPECTED_RELEASE_TAG}")
if(NOT tag STREQUAL "" AND NOT tag STREQUAL "v${expected}")
  message(FATAL_ERROR "The requested tag does not match the source version")
endif()
execute_process(
  COMMAND "${AGP_BINARY}" --version
  RESULT_VARIABLE status
  OUTPUT_VARIABLE stdout
  OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT status STREQUAL "0" OR NOT stdout STREQUAL expected)
  message(FATAL_ERROR "Expected CLI version ${expected}, got '${stdout}' (exit ${status})")
endif()

if(CMAKE_HOST_WIN32)
  set(probe [=[
    $v = [Diagnostics.FileVersionInfo]::GetVersionInfo($env:AGP_TEST_BINARY)
    $expected = $env:AGP_TEST_VERSION
    $file = "$($v.FileMajorPart).$($v.FileMinorPart).$($v.FileBuildPart).$($v.FilePrivatePart)"
    $product = "$($v.ProductMajorPart).$($v.ProductMinorPart).$($v.ProductBuildPart).$($v.ProductPrivatePart)"
    if ($v.FileVersion -cne $expected -or $v.ProductVersion -cne $expected -or
        $file -cne "$expected.0" -or $product -cne "$expected.0") {
      throw 'Windows file and product version metadata did not match the CLI'
    }
]=])
  execute_process(
    COMMAND "${CMAKE_COMMAND}" -E env "AGP_TEST_BINARY=${AGP_BINARY}" "AGP_TEST_VERSION=${expected}"
      powershell -NoProfile -NonInteractive -Command "${probe}"
    RESULT_VARIABLE status
  )
  if(NOT status STREQUAL "0")
    message(FATAL_ERROR "Windows executable version check failed")
  endif()
endif()
