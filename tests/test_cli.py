from roblox_webcam_vr.cli import build_parser


def test_system_info_flag_parses() -> None:
    args = build_parser().parse_args(["--system-info"])
    assert args.system_info is True


def test_default_system_info_is_false() -> None:
    args = build_parser().parse_args([])
    assert args.system_info is False
