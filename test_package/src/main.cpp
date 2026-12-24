import nfh;

auto main() -> int
{
    return nfh::TypeList<int, float>::size() != 2;
}
