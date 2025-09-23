<?php
$uploadDir = "uploads/"; // Make sure this folder is writable

// Function to handle file upload
function handleUpload($fieldName, $uploadDir) {
    if (isset($_FILES[$fieldName]) && $_FILES[$fieldName]['error'] === UPLOAD_ERR_OK) {
        $filename = basename($_FILES[$fieldName]['name']);
        $tmpPath = $_FILES[$fieldName]['tmp_name'];
        $destination = $uploadDir . $filename;

        if (move_uploaded_file($tmpPath, $destination)) {
            echo "Uploaded $fieldName as $filename<br>";
        } else {
            echo "Failed to move $fieldName<br>";
        }
    } else {
        echo "No file uploaded for $fieldName or error occurred.<br>";
    }
}

// Create the upload directory if it doesn't exist
if (!file_exists($uploadDir)) {
    mkdir($uploadDir, 0777, true);
}

// Handle each file
handleUpload('file1', $uploadDir);
handleUpload('file2', $uploadDir);
handleUpload('file3', $uploadDir);
?>
