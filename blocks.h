#ifndef BLOCKS_H
#define BLOCKS_H

class Blocks {
public:
    char shape[4][4];

    virtual ~Blocks() {}

    // Xoay khoi 90 do dung chung cho hau het cac khoi
    virtual void rotate();
};

class BlockI : public Blocks { public: BlockI(); };
class BlockO : public Blocks { public: BlockO(); void rotate() override; }; // O khong doi hinh khi xoay
class BlockT : public Blocks { public: BlockT(); };
class BlockS : public Blocks { public: BlockS(); };
class BlockZ : public Blocks { public: BlockZ(); };
class BlockJ : public Blocks { public: BlockJ(); };
class BlockL : public Blocks { public: BlockL(); };

Blocks* createBlock(int type);

#endif // BLOCKS_H
