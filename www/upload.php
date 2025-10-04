<?php
// Check if the form was submitted

  //$uploadDir = __DIR__ . '/uploads/'; // full path (safer)
  //echo $uploadDir;
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    // Directory where files will be saved
    $uploadDir = '/home/mtalbi/Desktop/webserv/www/uploads/'; // full path (safer)
    


    // Create the directory if it doesn't exist
    if (!file_exists($uploadDir)) {
        mkdir($uploadDir, 0777, true);
    }

    // Get the file information
    $file = $_FILES['fileToUpload'];
    // Check for errors
    if ($file['error'] !== UPLOAD_ERR_OK) {
        die("❌ Error uploading file. Code: " . $file['error']);
    }

    // Extract file info
    $fileName = basename($file['name']);
    $tmpPath = $file['tmp_name'];
    $destination = $uploadDir . $fileName;

    // Optional: validate file type
    $allowedTypes = ['image/jpeg', 'image/png', 'image/gif', 'text/plain', 'application/pdf'];
    $fileType = mime_content_type($tmpPath);

    if (!in_array($fileType, $allowedTypes)) {
        die("❌ Invalid file type: $fileType");
    }

    // Move file to uploads directory
    if (move_uploaded_file($tmpPath, $destination)) {
        echo "<h2>✅ Upload Successful!</h2>";
        echo "<p>File saved as: <strong>$fileName</strong></p>";
        echo "<a href='/uploads/$fileName' target='_blank'>View File</a><br>";
        echo "<a href='/index.html'>⬅ Back</a>";
    } else {
        echo "❌ Failed to move uploaded file.";
    }
} else {
    echo "⚠️ Invalid request method.";
}
?>
