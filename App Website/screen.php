<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.1//EN" "http://www.w3.org/TR/xhtml11/DTD/xhtml11.dtd">
<html xmlns="http://www.w3.org/1999/xhtml" xml:lang="en">
<head>
<meta http-equiv="Content-Type" content="text/html; charset=iso-8859-1" />
<meta name="description" content="JauntePE Screenshot" />
<link rel="stylesheet" type="text/css" href="files/main.css" />
<link rel="shortcut icon" href="files/main.ico" type="image/ico" />
<title>JauntePE Screenshot</title>
</head>
<body>
<div id="container">
<div id="head"><h1>JauntePE Screenshot</h1></div>

<div id="content">
<p>
<?php
$title=str_replace('"','',$_GET['title']);
echo "<center><h2>";
echo $title;
echo "</h2></center>";
?>
</p>
<p>
<?php
$image=str_replace('"','',$_GET['image']);
echo "<center><img src=\"files/";
echo $image;
echo ".png\" width='95%'></center>";
?>
</p>
<p>
<center>content &copy; JPE on SF and made available via <a href="http://en.wikipedia.org/wiki/Wikipedia:Text_of_Creative_Commons_Attribution-ShareAlike_3.0_Unported_License">CCA-ShareAlike</a></center>
<center>jpe icon &copy; lance lueloff aka kundalini</center>
<center>site css &copy; plastic of <a href="http://virtualplastic.net">virtual plastic</a></center>
</p>
</div>

<div id="menu">
<ul>
<li class="cat">
	<ul>
	<li><a href="index.html">Home</a></li>
	</ul>
</li>
<li class="cat active_cat">About
	<ul class="active">
	<li><a href="about.html">Overview</a></li>
	<li><a href="features.html">Features</a></li>
	<li class="active">Screenshots</li>
	<li><a href="getstart.html">Getting Started</a></li>
	</ul>
</li>
<li class="cat">
	<ul>
	<li><a href="tests.html">Testing</a></li>
	<li><a href="http://sourceforge.net/apps/phpbb/jauntepe/index.php">Forums</a></li>
	<li><a href="http://sourceforge.net/projects/jauntepe/files/">Downloads</a></li>
	</ul>
</li>
</ul> 
<center><a href="http://sourceforge.net/projects/jauntepe"><img src="http://sflogo.sourceforge.net/sflogo.php?group_id=373205&amp;type=13" width="120" height="30" alt="Get JauntePE at SourceForge.net. Fast, secure and Free Open Source software downloads" /></a></center>
</div>

</div>
</body>
</html>
