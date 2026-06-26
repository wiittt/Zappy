##
## EPITECH PROJECT, 2026
## test_message
## File description:
## test the messages handling
##

import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../src/ai'))

from unittest.mock import MagicMock, patch
from message import handle_broadcast, handle_eject, BROADCAST_RECEIVE

def setup_function():
    BROADCAST_RECEIVE.clear()

def test_handle_broadcast_stores_direction_and_text():
    handle_broadcast("message 3, hello team")
    assert len(BROADCAST_RECEIVE) == 1
    assert BROADCAST_RECEIVE[0]["direction"] == 3
    assert BROADCAST_RECEIVE[0]["text"] == "hello team"

def test_handle_broadcast_empty_text():
    handle_broadcast("message 0,")
    assert BROADCAST_RECEIVE[0]["text"] == ""

def test_handle_eject_valid():
    handle_eject("eject: 2")

def test_handle_eject_missing_direction():
    handle_eject("eject:")

def test_receive_message_dead(capsys):
    mock_socket = MagicMock()
    mock_socket.recv.return_value = b"dead\n"
    with patch("sys.exit") as mock_exit:
        from message import receive_message
        receive_message(mock_socket)
        mock_exit.assert_called_once_with(0)

def test_receive_message_normal():
    mock_socket = MagicMock()
    mock_socket.recv.return_value = b"ok\n"
    from message import receive_message
    result = receive_message(mock_socket)
    assert result == "ok"

def test_receive_message_broadcast_then_ok():
    mock_socket = MagicMock()
    mock_socket.recv.side_effect = [b"message 1, level 1\n", b"ok\n"]
    from message import receive_message
    result = receive_message(mock_socket)
    assert result == "ok"
    assert len(BROADCAST_RECEIVE) == 1