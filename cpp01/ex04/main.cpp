#include <fstream>
#include <iostream>
#include <string>

static void replaceAll( std::string &content, const std::string &s1, const std::string &s2 )
{
	std::string::size_type pos = content.find( s1 );

	while ( pos != std::string::npos )
	{
		content.replace( pos, s1.length(), s2 );
		pos = content.find( s1, pos + s2.length() );
	}
}

int main( int argc, char **argv )
{
	if ( argc != 4 )
	{
		std::cerr << "Usage: " << argv[0] << " <filename> <s1> <s2>" << std::endl;
		return 1;
	}

	const std::string s1 = argv[2];
	const std::string s2 = argv[3];

	if ( s1.empty() )
	{
		std::cerr << "Error: s1 must not be empty" << std::endl;
		return 1;
	}

	std::ifstream input( argv[1] );
	if ( !input.is_open() )
	{
		std::cerr << "Error: cannot open input file" << std::endl;
		return 1;
	}

	std::string content;
	std::getline( input, content, '\0' );
	if ( input.bad() )
	{
		std::cerr << "Error: failed while reading input file" << std::endl;
		return 1;
	}

	replaceAll( content, s1, s2 );

	std::string outputName = std::string( argv[1] ) + ".replace";
	std::ofstream output( outputName.c_str() );
	if ( !output.is_open() )
	{
		std::cerr << "Error: cannot create output file" << std::endl;
		return 1;
	}

	output << content;
	output.flush();
	if ( output.fail() )
	{
		std::cerr << "Error: failed while writing output file" << std::endl;
		return 1;
	}
	return 0;
}
