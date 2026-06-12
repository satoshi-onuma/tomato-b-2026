import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/home/komodamuneo/tomato_ws/src/tomato-b-2026/install/py_pubsub'
