<?php
// Folder where your downloadable files are stored
// $downloadDir = __DIR__ . '/files/';

// Check if 'file' parameter is set
// if (!isset($_GET['file']) || empty($_GET['file'])) {
//     die("No file specified.");
// }

//$filename = basename($_GET['file']);  // Prevent directory traversal attacks
$filepath = "/home/mtalbi/goinfre/file222.png";

// Check if file exists
if (!file_exists($filepath)) {
    die("File not found.");
}

// Set headers to initiate file download
header('Content-Description: File Transfer');
header('Content-Type: application/octet-stream');
header('Content-Disposition: attachment; filename="' . $filename . '"');
header('Expires: 0');
header('Cache-Control: must-revalidate');
header('Pragma: public');
header('Content-Length: ' . filesize($filepath));

// Clear output buffering
ob_clean();
flush();

// Read the file and send it to the output buffer
readfile($filepath);
exit;
?>
