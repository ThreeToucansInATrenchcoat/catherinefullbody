        case Cmd::BindUniformBuffer:
            root9_apply_uniform(c.i[0],c.i[1],c.a[0],c.a[1],c.mask==root9_uniform_magic?blob(sizeof(catherine::root9::RigidPacket)):nullptr);
            c02_uniform_provenance::apply(c.i[0],c.i[1],c.a[0],c.a[1],c.mask);
            c03_apply_uniform(c.i[0],c.i[1],c.a[0],c.a[1],c.mask==c03_uniform_magic&&c.blob<list.blobs.size()&&list.blobs[c.blob].size()==sizeof(CatherineC03RigidPacket)?blob(sizeof(CatherineC03RigidPacket)):nullptr);
            if (c.i[0] >= 0 && c.i[0] < kStages && c.i[1] >= 0 && c.i[1] < 18) s.uniforms[c.i[0]][c.i[1]] = {c.a[0], c.a[1]};
            break;
        case Cmd::BindTexture:
            if (c.i[0] >= 0 && c.i[0] < kStages && c.i[1] >= 0 && c.i[1] < 32) s.textures[c.i[0]][c.i[1]] = c.a[0];
            break;
        case Cmd::BindVertexBuffer:
            if (c.i[0] >= 0 && c.i[0] < 16) s.vertex_buffers[c.i[0]] = {c.a[0], c.a[1]};
            break;
