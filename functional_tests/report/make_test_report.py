import json     # to use json
import shutil   # to copy a file
import os       # to list files
from openpyxl import Workbook, load_workbook, worksheet

# Specify the directory containing JSON files
# This script is expected to be invoked from <Project>/build directory
json_directory_path = os.path.expanduser("test_logs")

# Specify the test report template file path
template_file_path = os.path.expanduser("test_logs/SoftwareUnitTestReport_template.xlsx")

# Specify the test report file path
test_report_path = os.path.expanduser("test_logs/SWUnitTestReport.xlsx")

def process_json_file_for_unit_test_report(json_directory_path):
    # List all files in the directory
    print(f"Json directory of Host: {json_directory_path}")
    print(f"Json directory of Target: {json_directory_path_target}")
    print(f"Template file: {template_file_path}")
    print(f"Test report file: {test_report_path}")

    try:
        json_files = [f for f in os.listdir(json_directory_path) if f.endswith('unit_test.json')]
    except FileNotFoundError:
        print(f"Error: '{json_directory_path}' not found.")

    try:
        json_files += [f for f in os.listdir(json_directory_path_target) if f.endswith('unit_test.json')]
    except FileNotFoundError:
        print(f"Error: '{json_directory_path_target}' not found.")

    # Get the count of JSON files
    json_file_count = len(json_files)

    # Start processing if JSON file exists
    if json_file_count > 0:
        # Create a new test report file from the existing template file
        copy_file(template_file_path, test_report_path)

        # Open the test report file
        workbook = load_workbook(test_report_path)
        
        # Get the template sheets to copy them
        source_result_sheet = "Test_result"
        source_failure_sheet = "Test_failure"

        # Counter for the processed JSON files
        file_count = 1

        # Process each JSON file in the directory
        for json_file in json_files:
            json_file_path = os.path.join(json_directory_path, json_file)
            with open(json_file_path, 'r') as file:
                json_content = json.load(file)

            # Process JSON and add data to the "Test_summary" sheet
            target_sheet = workbook[f"Test_summary"]
            add_data_to_summary_sheet(file_count, json_file, json_content, target_sheet)

            # Create a new Test_result sheet from the template sheet
            dest_result_sheet = f"Test_result_{file_count}"
            copy_sheet_within_workbook(workbook, source_result_sheet, dest_result_sheet)

            # Process JSON and add data to the 'Test_result' sheet
            target_sheet = workbook[f"Test_result_{file_count}"]
            add_data_to_result_sheet(json_file, json_content, target_sheet)

            # If failures exist, process them
            failures = json_content.get("failures")
            if failures > 0:
                # Create a new Test_result sheet from the template sheet
                dest_failure_sheet = f"Test_failure_{file_count}"
                copy_sheet_within_workbook(workbook, source_failure_sheet, dest_failure_sheet)

                # Process JSON and add data to the 'Test_failure' sheet
                target_sheet = workbook[f"Test_failure_{file_count}"]
                add_data_to_failure_sheet(json_file, json_content, target_sheet)

            # Save the modified workbook
            workbook.save(test_report_path)

            # Increment the counter
            file_count += 1
        
        # Remove the template sheet
        sheet = workbook[source_result_sheet]
        workbook.remove(sheet)
        sheet = workbook[source_failure_sheet]
        workbook.remove(sheet)

        # Save the modified workbook
        workbook.save(test_report_path)

    else:
        print("There is no JSON file!")

def add_data_to_summary_sheet(file_count, json_file, json_content, sheet):
    # Define column indices using integers
    A, B, C, D, E, F = 1, 2, 3, 4, 5, 6

    # Extract test results from a file
    tests = json_content.get("tests")
    failures = json_content.get("failures")
    disabled = json_content.get("disabled")
    errors = json_content.get("errors")

    # Split the json_file name into its name and extension parts
    file_name, extension = os.path.splitext(json_file)

    # Add test results
    last_row = 11
    current_row = last_row + file_count
    sheet.cell(current_row, A, file_count)
    sheet.cell(current_row, B, file_name)
    sheet.cell(current_row, C, tests)
    sheet.cell(current_row, D, failures)
    sheet.cell(current_row, E, disabled)
    sheet.cell(current_row, F, errors)

def add_data_to_result_sheet(json_file, json_content, sheet):
    # Define column indices using integers
    A, B, C, D, E, F = 1, 2, 3, 4, 5, 6

    # Extract overall test results
    tests = json_content.get("tests")
    failures = json_content.get("failures")
    timestamp = json_content.get("timestamp")

    # Split the json_file name into its name and extension parts
    file_name, extension = os.path.splitext(json_file)

    # Add overall test results data
    sheet.cell(3, C, file_name)
    sheet.cell(4, C, timestamp)
    sheet.cell(5, C, tests)
    sheet.cell(6, C, failures)

    # Extract testsuites data
    testsuites = json_content.get("testsuites", [])

    # Add testsuites data
    start_row = 8
    count = 1
    for suite in testsuites:
        name = suite.get("name", "")
        tests = suite.get("tests", "")
        failures = suite.get("failures", "")
        disabled = suite.get("disabled", "")
        errors = suite.get("errors", "")
        # print(f"Test Suite: {name}, {tests}, {failures}, {disabled}, {errors}")

        sheet.cell(start_row + count, A, count)
        sheet.cell(start_row + count, B, name)
        sheet.cell(start_row + count, C, tests)
        sheet.cell(start_row + count, D, failures)
        sheet.cell(start_row + count, E, disabled)
        sheet.cell(start_row + count, F, errors)
        count +=1

def add_data_to_failure_sheet(json_file, json_content, sheet):
    # Extract testsuites data
    testsuites = json_content.get("testsuites", [])

    # Split the json_file name into its name and extension parts
    file_name, extension = os.path.splitext(json_file)
    
    # Add file name
    sheet.cell(2, 2, file_name)

    # Add failures data
    current_row = 4
    for suite in testsuites:
        suite_name = suite.get("name", "")
        suite_failures = suite.get("failures", "")
        # print(f"Test Suite: {suite_name}")

        if suite_failures > 0:
            sheet.cell(current_row, 1, suite_name)
            current_row +=1
            testsuite = suite.get("testsuite", [])

            for test in testsuite:
                test_name = test.get("name", "")
                test_failure = test.get("failures", [])
                number_of_failure = len(test_failure)

                if number_of_failure > 0:
                    # print(f"There is a failure in {test_name}")
                    sheet.cell(current_row, 2, test_name)
                    current_row +=1
                    for failure in test_failure:
                        failure_string = failure.get("failure", "")
                        sheet.cell(current_row, 3, failure_string)
                        current_row +=1
                # else:
                #     print(f"There is no failure in {test_name}")        
        # else:
        #     print(f"There is no failure in {suite_name}")
        
        #current_row = sheet.max_row + 1

def copy_file(source_path, destination_path):
    try:
        # Remove the destination file if it exists
        if os.path.exists(destination_path):
            os.remove(destination_path)
            print(f"Existing file at '{destination_path}' removed.")
        
        # Copy the file from source to destination
        shutil.copy(source_path, destination_path)
        print(f"File copied from '{source_path}' to '{destination_path}' successfully.")
    except FileNotFoundError:
        print(f"Error: The source file '{source_path}' not found.")
    except Exception as e:
        print(f"Error: {e}")

def copy_sheet_within_workbook(workbook, source_sheet_name, destination_sheet_name):
    # Get the source sheet
    source_sheet = workbook[source_sheet_name]
    
    # Copy the sheet within the same workbook
    new_sheet = workbook.copy_worksheet(source_sheet)
    new_sheet.title = destination_sheet_name
    
    print(f"Sheet '{source_sheet_name}' copied to '{destination_sheet_name}' within the workbook successfully.")


# Parse Google Test results in Json files and add data to Test report file
process_json_file_for_unit_test_report(json_directory_path)
