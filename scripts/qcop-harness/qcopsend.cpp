// Test helper (not part of the product): send one QCop message from the guest.
// Usage: qcopsend <channel> <message> [int-argument]
// Links against the vendor libqpe/libqte, so the wire format is the vendor's.
#include <qapplication.h>
#include <qcopenvelope_qws.h>
#include <stdlib.h>

int main( int argc, char** argv )
{
    if ( argc < 3 ) return 2;
    QApplication app( argc, argv, QApplication::GuiClient );
    QCopEnvelope e( argv[1], argv[2] );
    if ( argc > 3 )
        e << atoi( argv[3] );
    return 0;
}
